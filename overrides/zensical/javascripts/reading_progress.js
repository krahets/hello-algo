// Only direct chapter children are book sections. Language roots share their keys.
(() => {
  const nav = document.querySelector(".md-nav--primary");
  const end = document.querySelector("[data-reading-end]");
  if (!nav || !end) return;

  const sections = new Map();
  const page = location.pathname.replace(/index\.html$/, "");
  let current;
  for (const link of nav.querySelectorAll(
    'nav[data-md-level="1"] > .md-nav__list > .md-nav__item > a.md-nav__link[href]'
  )) {
    if (link.origin !== location.origin || link.hash || !link.pathname.startsWith(__md_scope.pathname)) continue;
    const path = link.pathname.slice(__md_scope.pathname.length).replace(/\/$/, "");
    const key = "hello-algo:read:" + path;
    sections.set(key, link);
    if (link.pathname === page) current = key;
  }
  if (!sections.size) return;

  const template = end.querySelector("#reading-progress").content;
  const button = template.querySelector(".ha-read");
  const clear = template.querySelector(".ha-clear");
  const ring = template.querySelector(".ha-progress");
  const arc = ring.querySelector(".ha-arc");
  const marks = new Map();
  const active = sections.get(current);
  let undone = false;

  function render(key, read, animate = false) {
    const link = sections.get(key);
    const mark = marks.get(key);
    if (read === Boolean(mark)) return;
    link.parentElement.classList.toggle("ha-section", read || key === current);
    if (!read) {
      if (mark === document.activeElement) link.focus({ preventScroll: true });
      mark.remove();
      marks.delete(key);
    } else {
      if (key === current) ring.remove();
      const tick = button.cloneNode(true);
      tick.classList.toggle("ha-finish", animate);
      tick.setAttribute("aria-label", tick.title + " · " + link.textContent.trim());
      tick.addEventListener("click", () => remove([key]));
      link.after(tick);
      marks.set(key, tick);
    }
    clear.hidden = !marks.size;
  }

  function disable() {
    for (const mark of marks.values()) mark.remove();
    marks.clear();
    ring.remove();
    clear.hidden = true;
    clear.remove();
    nav.classList.remove("ha-ready");
    for (const row of nav.querySelectorAll(".ha-section")) row.classList.remove("ha-section");
  }

  // Read back just the affected keys. A blocked store must not leave stale controls.
  function sync(keys, area) {
    let states;
    try {
      const store = window.localStorage;
      if (area && area !== store) return;
      if (!clear.isConnected) keys = sections.keys();
      states = Array.from(keys, key => [key, store.getItem(key) === "1"]);
    } catch {
      disable();
      return false;
    }
    if (!clear.isConnected) {
      nav.append(clear);
      nav.classList.add("ha-ready");
    }
    for (const [key, read] of states) render(key, read);
    if (active && !marks.has(current) && !ring.isConnected) {
      active.parentElement.classList.add("ha-section");
      ring.setAttribute("aria-label", active.textContent.trim());
      active.after(ring);
      restore();
    }
    return true;
  }

  function remove(keys) {
    try {
      for (const key of keys) localStorage.removeItem(key);
    } catch {
      // Even a partial clear must reflect what is still in storage.
    }
    if (marks.has(current) && keys.includes(current)) undone = true;
    sync(keys);
  }

  function complete() {
    try {
      localStorage.setItem(current, "1");
    } catch {
      sync([current]);
      return;
    }
    render(current, true, true);
  }

  // Only a downward gesture crossing the text boundary can finish a long section.
  // A restored position, an anchor jump or a layout change only updates the arc.
  let previous = window.scrollY;
  let gestureTarget = null;
  let gestureUntil = 0;
  let dragging = false;
  let from = null;
  let frame = 0;

  function paint() {
    frame = 0;
    const start = from;
    from = null;
    if (!ring.isConnected || document.hidden) return;
    const y = window.scrollY;
    const distance = y + end.getBoundingClientRect().top - window.innerHeight;
    const fraction = distance > 0 ? Math.max(0, Math.min(1, y / distance)) : 0;
    const remaining = String(Math.round((1 - fraction) * 1000) / 1000);
    const percent = String(Math.round(fraction * 100));
    if (arc.getAttribute("stroke-dashoffset") !== remaining) arc.setAttribute("stroke-dashoffset", remaining);
    if (ring.getAttribute("aria-valuenow") !== percent) ring.setAttribute("aria-valuenow", percent);
    if (start === null) return;
    const crossed = distance > 0 ? start < distance && y >= distance : start === 0 && !undone && !location.hash;
    if (crossed) complete();
  }

  function schedule() {
    if (!frame && ring.isConnected) frame = requestAnimationFrame(paint);
  }

  function reset() {
    previous = window.scrollY;
    gestureTarget = null;
    gestureUntil = 0;
    dragging = false;
    from = null;
  }

  function restore() {
    reset();
    schedule();
  }

  if (!sync(sections.keys())) return;
  clear.addEventListener("click", () => {
    if (!window.confirm(clear.dataset.confirm)) return;
    if (document.activeElement === clear) (active || sections.values().next().value).focus({ preventScroll: true });
    remove([...sections.keys()]);
  });
  window.addEventListener("storage", event => {
    if (event.key === null) sync(sections.keys(), event.storageArea);
    else if (sections.has(event.key)) sync([event.key], event.storageArea);
  });
  window.addEventListener("pageshow", event => {
    if (event.persisted) sync(sections.keys());
    restore();
  });
  if (!active) return;

  // An input can start a sequence of inertial scroll events.
  function gesture(event) {
    if (event) gestureTarget = event.target;
    gestureUntil = performance.now() + 200;
  }
  window.addEventListener("wheel", event => {
    if (event.deltaY > 0 && !event.ctrlKey) gesture(event);
    else gestureUntil = 0;
  }, { passive: true });
  window.addEventListener("touchmove", gesture, { passive: true });
  window.addEventListener("keydown", event => {
    const target = event.composedPath()[0];
    if (event.ctrlKey || event.metaKey || event.altKey || event.shiftKey) return;
    if (!(target instanceof Element) || target.isContentEditable || target.matches("input, textarea, select")) return;
    if (!["ArrowDown", "PageDown", "End", " "].includes(event.key)) return;
    gesture(event);
  });
  window.addEventListener("pointerdown", event => {
    reset();
    dragging = event.target === document.documentElement && event.button === 0;
  });
  window.addEventListener("pointerup", event => {
    if (dragging) gesture(event); // The final scroll can arrive after pointerup.
    dragging = false;
  });
  window.addEventListener("pointercancel", () => { dragging = false; });
  window.addEventListener("blur", reset);

  // A nested scroller can consume its own input. The auto-following TOC cannot
  // consume a gesture that started in the article.
  document.addEventListener("scroll", event => {
    if (event.target !== document && event.target.contains(gestureTarget)) gestureUntil = 0;
  }, true);
  window.addEventListener("scroll", () => {
    schedule();
    const y = window.scrollY;
    if (y === previous) return;
    if (y > previous && (dragging || performance.now() < gestureUntil)) {
      from ??= previous;
      gesture();
    } else {
      from = null;
    }
    previous = y;
  }, { passive: true });
  window.addEventListener("click", reset, true);
  window.addEventListener("hashchange", restore);
  document.addEventListener("visibilitychange", restore);
  window.addEventListener("resize", schedule);
  new ResizeObserver(schedule).observe(end.parentElement);

  // One-screen sections can also finish without scrolling. Respect a local undo.
  end.querySelector('a[rel="next"]')?.addEventListener("click", () => {
    if (!ring.isConnected || undone || document.hidden) return;
    const top = end.getBoundingClientRect().top;
    if (top >= 0 && window.scrollY + top <= window.innerHeight) complete();
  });
})();

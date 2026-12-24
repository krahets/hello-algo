/*
 * File: edit_distance.rs
 * Created Time: 2023-07-09
 * Author: codingonion (coderonion@gmail.com)
 */

/* Редакционное расстояние: полный перебор */
fn edit_distance_dfs(s: &[char], t: &[char], i: usize, j: usize) -> i32 {
    // Если s и t пусты, вернуть 0
    if i == 0 && j == 0 {
        return 0;
    }
    // Если s пуста, вернуть длину t
    if i == 0 {
        return j as i32;
    }
    // Если t пуста, вернуть длину s
    if j == 0 {
        return i as i32;
    }
    // Если символы совпадают, пропустить оба
    if s[i - 1] == t[j - 1] {
        return edit_distance_dfs(s, t, i - 1, j - 1);
    }
    // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
    let insert = edit_distance_dfs(s, t, i, j - 1);
    let delete = edit_distance_dfs(s, t, i - 1, j);
    let replace = edit_distance_dfs(s, t, i - 1, j - 1);
    // Вернуть минимальное число правок
    std::cmp::min(std::cmp::min(insert, delete), replace) + 1
}

/* Редакционное расстояние: поиск с мемоизацией */
fn edit_distance_dfs_mem(s: &[char], t: &[char], mem: &mut Vec<Vec<i32>>, i: usize, j: usize) -> i32 {
    // Если s и t пусты, вернуть 0
    if i == 0 && j == 0 {
        return 0;
    }
    // Если s пуста, вернуть длину t
    if i == 0 {
        return j as i32;
    }
    // Если t пуста, вернуть длину s
    if j == 0 {
        return i as i32;
    }
    // Если результат сохранён, сразу вернуть его
    if mem[i][j] != -1 {
        return mem[i][j];
    }
    // Если символы совпадают, пропустить оба
    if s[i - 1] == t[j - 1] {
        return edit_distance_dfs_mem(s, t, mem, i - 1, j - 1);
    }
    // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
    let insert = edit_distance_dfs_mem(s, t, mem, i, j - 1);
    let delete = edit_distance_dfs_mem(s, t, mem, i - 1, j);
    let replace = edit_distance_dfs_mem(s, t, mem, i - 1, j - 1);
    // Сохранить и вернуть минимальное число правок
    mem[i][j] = std::cmp::min(std::cmp::min(insert, delete), replace) + 1;
    mem[i][j]
}

/* Редакционное расстояние: динамическое программирование */
fn edit_distance_dp(s: &[char], t: &[char]) -> i32 {
    let (n, m) = (s.len(), t.len());
    let mut dp = vec![vec![0; m + 1]; n + 1];
    // Переход: первая строка и первый столбец
    for i in 1..=n {
        dp[i][0] = i as i32;
    }
    for j in 1..=m {
        dp[0][j] = j as i32;
    }
    // Переход: остальные строки и столбцы
    for i in 1..=n {
        for j in 1..=m {
            if s[i - 1] == t[j - 1] {
                // Если символы совпадают, пропустить оба
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
                dp[i][j] =
                    std::cmp::min(std::cmp::min(dp[i][j - 1], dp[i - 1][j]), dp[i - 1][j - 1]) + 1;
            }
        }
    }
    dp[n][m]
}

/* Редакционное расстояние: динамическое программирование с экономией памяти */
fn edit_distance_dp_comp(s: &[char], t: &[char]) -> i32 {
    let (n, m) = (s.len(), t.len());
    let mut dp = vec![0; m + 1];
    // Переход: первая строка
    for j in 1..=m {
        dp[j] = j as i32;
    }
    // Переход: остальные строки
    for i in 1..=n {
        // Переход: первый столбец
        let mut leftup = dp[0]; // Временно сохранить dp[i-1, j-1]
        dp[0] = i as i32;
        // Переход: остальные столбцы
        for j in 1..=m {
            let temp = dp[j];
            if s[i - 1] == t[j - 1] {
                // Если символы совпадают, пропустить оба
                dp[j] = leftup;
            } else {
                // Минимум правок равен 1 плюс минимум по трём вариантам: вставка, удаление и замена
                dp[j] = std::cmp::min(std::cmp::min(dp[j - 1], dp[j]), leftup) + 1;
            }
            leftup = temp; // Обновить значение dp[i-1, j-1] для следующей итерации
        }
    }
    dp[m]
}

/* Основная программа */
pub fn main() {
    let source = "bag";
    let target = "pack";
    let s: Vec<char> = source.chars().collect();
    let t: Vec<char> = target.chars().collect();
    let (n, m) = (s.len(), t.len());

    // Полный перебор
    let res = edit_distance_dfs(&s, &t, n, m);
    println!("Для преобразования {source} в {target} требуется минимум правок: {res}.");

    // Поиск с мемоизацией
    let mut mem = vec![vec![0; m + 1]; n + 1];
    for row in mem.iter_mut() {
        row.fill(-1);
    }
    let res = edit_distance_dfs_mem(&s, &t, &mut mem, n, m);
    println!("Для преобразования {source} в {target} требуется минимум правок: {res}.");

    // Динамическое программирование
    let res = edit_distance_dp(&s, &t);
    println!("Для преобразования {source} в {target} требуется минимум правок: {res}.");

    // Динамическое программирование с экономией памяти
    let res = edit_distance_dp_comp(&s, &t);
    println!("Для преобразования {source} в {target} требуется минимум правок: {res}.");
}

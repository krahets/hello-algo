---
comments: true
---

# 16.1 &nbsp; Установка среды программирования

## 16.1.1 &nbsp; Установка IDE

Для работы на своём компьютере мы рекомендуем VS Code — легковесную интегрированную среду разработки (IDE) с открытым исходным кодом. Перейдите на [официальный сайт VS Code](https://code.visualstudio.com/), выберите версию для своей операционной системы, скачайте и установите её.

![Загрузка VS Code с официального сайта](installation.assets/vscode_installation.png){ class="animation-figure" }

<p align="center"> Рисунок 16-1 &nbsp; Загрузка VS Code с официального сайта </p>

Благодаря большому выбору расширений в VS Code можно запускать и отлаживать программы на большинстве языков программирования. Например, чтобы отлаживать код на Python, достаточно установить набор расширений Python Extension Pack. На рисунке 16-2 показано, как это сделать.

![Установка набора расширений в VS Code](installation.assets/vscode_extension_installation.png){ class="animation-figure" }

<p align="center"> Рисунок 16-2 &nbsp; Установка набора расширений в VS Code </p>

## 16.1.2 &nbsp; Установка инструментов для разных языков

### 1. &nbsp; Среда для Python

1. Скачайте и установите [Miniconda3](https://docs.conda.io/en/latest/miniconda.html). Требуется Python версии 3.10 или новее.
2. Введите `python` в строке поиска каталога расширений VS Code и установите Python Extension Pack.
3. При желании установите инструмент для форматирования кода, выполнив в командной строке `pip install black`.

### 2. &nbsp; Среда для C/C++

1. Установите компилятор с поддержкой C++20.

    - В Windows установите MinGW-w64 по [официальному руководству VS Code](https://code.visualstudio.com/docs/cpp/config-mingw#_installing-the-mingw-w64-toolchain).
    - В macOS выполните в терминале `xcode-select --install`.
    - В Ubuntu выполните `sudo apt install build-essential`.

2. Найдите `C/C++` в каталоге расширений VS Code и установите расширение C/C++ от Microsoft.

### 3. &nbsp; Среда для Java

1. Скачайте JDK 17 с сайта [Eclipse Temurin](https://adoptium.net/temurin/releases/) и установите его.
2. Введите `java` в строке поиска каталога расширений VS Code и установите Extension Pack for Java.

### 4. &nbsp; Среда для C\#

1. Скачайте и установите [.NET 8.0](https://dotnet.microsoft.com/en-us/download).
2. Введите `C# Dev Kit` в строке поиска каталога расширений VS Code и установите C# Dev Kit (см. [руководство по настройке](https://code.visualstudio.com/docs/csharp/get-started)).
3. Можно также воспользоваться Visual Studio (см. [руководство по установке](https://learn.microsoft.com/ru-ru/visualstudio/install/install-visual-studio?view=vs-2022)).

### 5. &nbsp; Среда для Go

1. Скачайте и установите [Go](https://go.dev/dl/).
2. Введите `go` в строке поиска каталога расширений VS Code и установите расширение Go.
3. Нажмите `Ctrl + Shift + P`, чтобы открыть палитру команд. Введите go, выберите `Go: Install/Update Tools`, отметьте все инструменты и установите их.

### 6. &nbsp; Среда для Swift

1. Скачайте и установите [Swift](https://www.swift.org/download/).
2. Введите `swift` в строке поиска каталога расширений VS Code и установите расширение [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=swiftlang.swift-vscode).

### 7. &nbsp; Среда для JavaScript

1. Скачайте и установите [Node.js](https://nodejs.org/en/).
2. При желании установите инструмент для форматирования кода. Для этого введите `Prettier` в строке поиска каталога расширений VS Code и установите найденное расширение.

### 8. &nbsp; Среда для TypeScript

1. Выполните те же шаги, что и при установке среды для JavaScript.
2. Установите [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation).
3. Введите `typescript` в строке поиска каталога расширений VS Code и установите расширение [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors).

### 9. &nbsp; Среда для Dart

1. Скачайте и установите [Dart](https://dart.dev/get-dart).
2. Введите `dart` в строке поиска каталога расширений VS Code и установите расширение [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code).

### 10. &nbsp; Среда для Rust

1. Скачайте и установите [Rust](https://www.rust-lang.org/tools/install).
2. Введите `rust` в строке поиска каталога расширений VS Code и установите расширение [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer).

### 11. &nbsp; Среда для Kotlin

1. Установите JDK, как описано в разделе о Java, а затем [компилятор Kotlin для командной строки](https://kotlinlang.org/docs/command-line.html).
2. Из корня репозитория перейдите в `ru/codes/kotlin/chapter_sorting`. Скомпилируйте пример пузырьковой сортировки командой `kotlinc bubble_sort.kt -include-runtime -d sort.jar` и запустите его командой `java -jar sort.jar`.

### 12. &nbsp; Среда для Ruby

1. Скачайте и установите [Ruby](https://www.ruby-lang.org/en/documentation/installation/).
2. Из корня репозитория перейдите в `ru/codes/ruby/chapter_sorting` и запустите пример пузырьковой сортировки командой `ruby bubble_sort.rb`.

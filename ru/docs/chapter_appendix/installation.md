# Установка среды программирования

## Установка IDE

Для работы на своём компьютере мы рекомендуем VS Code — легковесную интегрированную среду разработки (IDE) с открытым исходным кодом. Перейдите на [официальный сайт VS Code](https://code.visualstudio.com/), выберите версию для своей операционной системы, скачайте и установите её.

![Загрузка VS Code с официального сайта](installation.assets/vscode_installation.png)

Благодаря большому выбору расширений в VS Code можно запускать и отлаживать программы на большинстве языков программирования. Например, чтобы отлаживать код на Python, достаточно установить набор расширений Python Extension Pack. На рисунке ниже показано, как это сделать.

![Установка набора расширений в VS Code](installation.assets/vscode_extension_installation.png)

## Установка инструментов для разных языков

### Среда для Python

1. Скачайте и установите [Miniconda3](https://docs.conda.io/en/latest/miniconda.html). Требуется Python версии 3.10 или новее.
2. Введите `python` в строке поиска каталога расширений VS Code и установите Python Extension Pack.
3. При желании установите инструмент для форматирования кода, выполнив в командной строке `pip install black`.

### Среда для C/C++

1. Установите компилятор с поддержкой C++20.

    - В Windows установите MinGW-w64 UCRT64 GCC через [MSYS2](https://www.msys2.org/) (выполните `pacman -S mingw-w64-ucrt-x86_64-gcc` в терминале MSYS2 UCRT64) и добавьте `C:\msys64\ucrt64\bin` в переменную `PATH` (см. [официальное руководство VS Code по MinGW](https://code.visualstudio.com/docs/cpp/config-mingw)).
    - В macOS выполните в терминале `xcode-select --install`.
    - В Ubuntu выполните `sudo apt install build-essential`.

2. Введите `C/C++` в строке поиска каталога расширений VS Code и установите расширение C/C++ от Microsoft.
3. Откройте в VS Code папку `ru/codes/cpp`, а затем любой файл `.cpp` с функцией `main` (например, `chapter_array_and_linkedlist/array.cpp`).
4. Выполните команду «Выполнить задачу сборки» (Run Build Task, сочетание клавиш `Ctrl + Shift + B` или `Cmd + Shift + B` в macOS), чтобы скомпилировать файл по стандарту C++20. Исполняемый файл появится в том же каталоге.
5. Запустите полученную программу в терминале VS Code. Например, для `chapter_array_and_linkedlist/array.cpp` в Windows выполните `.\chapter_array_and_linkedlist\array.exe`, а в macOS и Linux — `./chapter_array_and_linkedlist/array`.

### Среда для Java

1. Скачайте и установите [OpenJDK](https://jdk.java.net/18/). Версия JDK должна быть выше 9.
2. Введите `java` в строке поиска каталога расширений VS Code и установите Extension Pack for Java.

### Среда для C#

1. Скачайте и установите [.NET 8.0](https://dotnet.microsoft.com/en-us/download).
2. Введите `C# Dev Kit` в строке поиска каталога расширений VS Code и установите C# Dev Kit (см. [руководство по настройке](https://code.visualstudio.com/docs/csharp/get-started)).
3. Можно также воспользоваться Visual Studio (см. [руководство по установке](https://learn.microsoft.com/ru-ru/visualstudio/install/install-visual-studio?view=vs-2022)).

### Среда для Go

1. Скачайте и установите [Go](https://go.dev/dl/).
2. Введите `go` в строке поиска каталога расширений VS Code и установите расширение Go.
3. Нажмите `Ctrl + Shift + P`, чтобы открыть палитру команд. Введите go, выберите `Go: Install/Update Tools`, отметьте все инструменты и установите их.

### Среда для Swift

1. Скачайте и установите [Swift](https://www.swift.org/download/).
2. Введите `swift` в строке поиска каталога расширений VS Code и установите расширение [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=sswg.swift-lang).

### Среда для JavaScript

1. Скачайте и установите [Node.js](https://nodejs.org/en/).
2. При желании установите инструмент для форматирования кода. Для этого введите `Prettier` в строке поиска каталога расширений VS Code и установите найденное расширение.

### Среда для TypeScript

1. Выполните те же шаги, что и при установке среды для JavaScript.
2. Установите [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation).
3. Введите `typescript` в строке поиска каталога расширений VS Code и установите расширение [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors).

### Среда для Dart

1. Скачайте и установите [Dart](https://dart.dev/get-dart).
2. Введите `dart` в строке поиска каталога расширений VS Code и установите расширение [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code).

### Среда для Rust

1. Скачайте и установите [Rust](https://www.rust-lang.org/tools/install).
2. Введите `rust` в строке поиска каталога расширений VS Code и установите расширение [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer).

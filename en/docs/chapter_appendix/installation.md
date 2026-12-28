# Setting up a programming environment

## Installing an IDE

We recommend VS Code, a lightweight, open-source integrated development environment (IDE), for working on your computer. Visit the [VS Code website](https://code.visualstudio.com/) to download and install the version for your operating system.

![Downloading VS Code from the official website](installation.assets/vscode_installation.png)

VS Code has a large collection of extensions that let you run and debug code in most programming languages. For example, installing the Python Extension Pack lets you debug Python code. The figure below shows how to install the pack.

![Installing an extension pack in VS Code](installation.assets/vscode_extension_installation.png)

## Setting up your language tools

### Python

1. Download and install [Miniconda3](https://docs.conda.io/en/latest/miniconda.html). You need Python 3.10 or later.
2. Search for `python` in the VS Code Extensions Marketplace and install the Python Extension Pack.
3. (Optional) Run `pip install black` at the command line to install the code formatter.

### C/C++

1. Install a C++20-capable compiler.

    - On Windows, install MinGW-w64 UCRT64 GCC through [MSYS2](https://www.msys2.org/) (run `pacman -S mingw-w64-ucrt-x86_64-gcc` in the MSYS2 UCRT64 terminal) and add `C:\msys64\ucrt64\bin` to `PATH` (see the [official VS Code MinGW guide](https://code.visualstudio.com/docs/cpp/config-mingw)).
    - On macOS, run `xcode-select --install`.
    - On Ubuntu, run `sudo apt install build-essential`.

2. Search for `C/C++` in the VS Code Extensions Marketplace and install the Microsoft C/C++ extension.
3. Open the `en/codes/cpp` folder in VS Code, then open a `.cpp` file containing `main` (for example, `chapter_array_and_linkedlist/array.cpp`).
4. Select “Run Build Task” (`Ctrl + Shift + B`, or `Cmd + Shift + B` on macOS) to compile the file with C++20 and generate the executable in the same directory.
5. Run the generated program in the VS Code terminal. For `chapter_array_and_linkedlist/array.cpp`, run `.\chapter_array_and_linkedlist\array.exe` on Windows, or `./chapter_array_and_linkedlist/array` on macOS and Linux.

### Java

1. Download and install a version of [OpenJDK](https://jdk.java.net/18/) newer than JDK 9.
2. Search for `java` in the VS Code Extensions Marketplace and install the Extension Pack for Java.

### C#

1. Download and install [.NET 8.0](https://dotnet.microsoft.com/en-us/download).
2. Search for `C# Dev Kit` in the VS Code Extensions Marketplace and install C# Dev Kit (see the [setup guide](https://code.visualstudio.com/docs/csharp/get-started)).
3. You can also use Visual Studio (see the [installation guide](https://learn.microsoft.com/en-us/visualstudio/install/install-visual-studio?view=vs-2022)).

### Go

1. Download and install [Go](https://go.dev/dl/).
2. Search for `go` in the VS Code Extensions Marketplace and install the Go extension.
3. Press `Ctrl + Shift + P` to open the Command Palette, type go, and choose `Go: Install/Update Tools`. Select all the tools and install them.

### Swift

1. Download and install [Swift](https://www.swift.org/download/).
2. Search for `swift` in the VS Code Extensions Marketplace and install [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=sswg.swift-lang).

### JavaScript

1. Download and install [Node.js](https://nodejs.org/en/).
2. (Optional) Search for `Prettier` in the VS Code Extensions Marketplace and install the code formatter.

### TypeScript

1. Follow the steps for setting up JavaScript.
2. Install [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation).
3. Search for `typescript` in the VS Code Extensions Marketplace and install [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors).

### Dart

1. Download and install [Dart](https://dart.dev/get-dart).
2. Search for `dart` in the VS Code Extensions Marketplace and install the [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code) extension.

### Rust

1. Download and install [Rust](https://www.rust-lang.org/tools/install).
2. Search for `rust` in the VS Code Extensions Marketplace and install [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer).

---
comments: true
---

# 16.1 &nbsp; Setting up a programming environment

## 16.1.1 &nbsp; Installing an IDE

We recommend VS Code, a lightweight, open-source integrated development environment (IDE), for working on your computer. Visit the [VS Code website](https://code.visualstudio.com/) to download and install the version for your operating system.

![Downloading VS Code from the official website](installation.assets/vscode_installation.png){ class="animation-figure" }

<p align="center"> Figure 16-1 &nbsp; Downloading VS Code from the official website </p>

VS Code has a large collection of extensions that let you run and debug code in most programming languages. For example, installing the Python Extension Pack lets you debug Python code. Figure 16-2 shows how to install the pack.

![Installing an extension pack in VS Code](installation.assets/vscode_extension_installation.png){ class="animation-figure" }

<p align="center"> Figure 16-2 &nbsp; Installing an extension pack in VS Code </p>

## 16.1.2 &nbsp; Setting up your language tools

### 1. &nbsp; Python

1. Download and install [Miniconda3](https://docs.conda.io/en/latest/miniconda.html). You need Python 3.10 or later.
2. Search for `python` in the VS Code Extensions Marketplace and install the Python Extension Pack.
3. (Optional) Run `pip install black` at the command line to install the code formatter.

### 2. &nbsp; C/C++

1. Install a C++20-capable compiler.

    - On Windows, follow the [official VS Code guide](https://code.visualstudio.com/docs/cpp/config-mingw#_installing-the-mingw-w64-toolchain) to install MinGW-w64.
    - On macOS, run `xcode-select --install`.
    - On Ubuntu, run `sudo apt install build-essential`.

2. Search for `C/C++` in the VS Code Extensions Marketplace and install the Microsoft C/C++ extension.

### 3. &nbsp; Java

1. Download and install JDK 17 from [Eclipse Temurin](https://adoptium.net/temurin/releases/).
2. Search for `java` in the VS Code Extensions Marketplace and install the Extension Pack for Java.

### 4. &nbsp; C\#

1. Download and install [.NET 8.0](https://dotnet.microsoft.com/en-us/download).
2. Search for `C# Dev Kit` in the VS Code Extensions Marketplace and install C# Dev Kit (see the [setup guide](https://code.visualstudio.com/docs/csharp/get-started)).
3. You can also use Visual Studio (see the [installation guide](https://learn.microsoft.com/en-us/visualstudio/install/install-visual-studio?view=vs-2022)).

### 5. &nbsp; Go

1. Download and install [Go](https://go.dev/dl/).
2. Search for `go` in the VS Code Extensions Marketplace and install the Go extension.
3. Press `Ctrl + Shift + P` to open the Command Palette, type go, and choose `Go: Install/Update Tools`. Select all the tools and install them.

### 6. &nbsp; Swift

1. Download and install [Swift](https://www.swift.org/download/).
2. Search for `swift` in the VS Code Extensions Marketplace and install [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=swiftlang.swift-vscode).

### 7. &nbsp; JavaScript

1. Download and install [Node.js](https://nodejs.org/en/).
2. (Optional) Search for `Prettier` in the VS Code Extensions Marketplace and install the code formatter.

### 8. &nbsp; TypeScript

1. Follow the steps for setting up JavaScript.
2. Install [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation).
3. Search for `typescript` in the VS Code Extensions Marketplace and install [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors).

### 9. &nbsp; Dart

1. Download and install [Dart](https://dart.dev/get-dart).
2. Search for `dart` in the VS Code Extensions Marketplace and install the [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code) extension.

### 10. &nbsp; Rust

1. Download and install [Rust](https://www.rust-lang.org/tools/install).
2. Search for `rust` in the VS Code Extensions Marketplace and install [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer).

### 11. &nbsp; Kotlin

1. Install the JDK as described in the Java section, then install the [Kotlin command-line compiler](https://kotlinlang.org/docs/command-line.html).
2. From the repository root, go to `en/codes/kotlin/chapter_sorting`. Compile the bubble sort example with `kotlinc bubble_sort.kt -include-runtime -d sort.jar`, then run it with `java -jar sort.jar`.

### 12. &nbsp; Ruby

1. Download and install [Ruby](https://www.ruby-lang.org/en/documentation/installation/).
2. From the repository root, go to `en/codes/ruby/chapter_sorting` and run `ruby bubble_sort.rb` to try the bubble sort example.

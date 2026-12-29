---
comments: true
---

# 16.1 &nbsp; 编程环境安装

## 16.1.1 &nbsp; 安装 IDE

推荐使用开源、轻量的 VS Code 作为本地集成开发环境（IDE）。访问 [VS Code 官网](https://code.visualstudio.com/)，根据操作系统选择相应版本的 VS Code 进行下载和安装。

![从官网下载 VS Code](installation.assets/vscode_installation.png){ class="animation-figure" }

<p align="center"> 图 16-1 &nbsp; 从官网下载 VS Code </p>

VS Code 拥有强大的扩展包生态系统，支持大多数编程语言的运行和调试。以 Python 为例，安装“Python Extension Pack”扩展包之后，即可进行 Python 代码调试。安装步骤如图 16-2 所示。

![安装 VS Code 扩展包](installation.assets/vscode_extension_installation.png){ class="animation-figure" }

<p align="center"> 图 16-2 &nbsp; 安装 VS Code 扩展包 </p>

## 16.1.2 &nbsp; 安装语言环境

### 1. &nbsp; Python 环境

1. 下载并安装 [Miniconda3](https://docs.conda.io/en/latest/miniconda.html)，需要 Python 3.10 或更新版本。
2. 在 VS Code 的扩展市场中搜索 `python`，安装 Python Extension Pack。
3. （可选）在命令行输入 `pip install black`，安装代码格式化工具。

### 2. &nbsp; C/C++ 环境

1. 安装支持 C++20 的编译器。

    - Windows 按照 [VS Code 官方教程](https://code.visualstudio.com/docs/cpp/config-mingw#_installing-the-mingw-w64-toolchain) 安装 MinGW-w64。
    - macOS 在终端执行 `xcode-select --install`。
    - Ubuntu 在终端执行 `sudo apt install build-essential`。

2. 在 VS Code 的扩展市场中搜索 `C/C++`，安装 Microsoft 提供的 C/C++ 扩展。

### 3. &nbsp; Java 环境

1. 从 [Eclipse Temurin](https://adoptium.net/temurin/releases/) 下载并安装 JDK 17。
2. 在 VS Code 的扩展市场中搜索 `java`，安装 Extension Pack for Java。

### 4. &nbsp; C# 环境

1. 下载并安装 [.NET 8.0](https://dotnet.microsoft.com/en-us/download)。
2. 在 VS Code 的扩展市场中搜索 `C# Dev Kit`，安装 C# Dev Kit（[配置教程](https://code.visualstudio.com/docs/csharp/get-started)）。
3. 也可使用 Visual Studio（[安装教程](https://learn.microsoft.com/zh-cn/visualstudio/install/install-visual-studio?view=vs-2022)）。

### 5. &nbsp; Go 环境

1. 下载并安装 [go](https://go.dev/dl/)。
2. 在 VS Code 的扩展市场中搜索 `go`，安装 Go。
3. 按快捷键 `Ctrl + Shift + P` 呼出命令栏，输入 go，选择 `Go: Install/Update Tools`，全部勾选并安装即可。

### 6. &nbsp; Swift 环境

1. 下载并安装 [Swift](https://www.swift.org/download/)。
2. 在 VS Code 的扩展市场中搜索 `swift`，安装 [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=swiftlang.swift-vscode)。

### 7. &nbsp; JavaScript 环境

1. 下载并安装 [Node.js](https://nodejs.org/en/)。
2. （可选）在 VS Code 的扩展市场中搜索 `Prettier`，安装代码格式化工具。

### 8. &nbsp; TypeScript 环境

1. 同 JavaScript 环境安装步骤。
2. 安装 [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation)。
3. 在 VS Code 的扩展市场中搜索 `typescript`，安装 [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors)。

### 9. &nbsp; Dart 环境

1. 下载并安装 [Dart](https://dart.dev/get-dart)。
2. 在 VS Code 的扩展市场中搜索 `dart`，安装 [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code)。

### 10. &nbsp; Rust 环境

1. 下载并安装 [Rust](https://www.rust-lang.org/tools/install)。
2. 在 VS Code 的扩展市场中搜索 `rust`，安装 [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer)。

### 11. &nbsp; Kotlin 环境

1. 按照 Java 环境的步骤安装 JDK，再安装 [Kotlin 命令行编译器](https://kotlinlang.org/docs/command-line.html)。
2. 在仓库根目录下的 `codes/kotlin/chapter_sorting` 文件夹中，执行 `kotlinc bubble_sort.kt -include-runtime -d sort.jar` 编译冒泡排序示例，再执行 `java -jar sort.jar` 运行示例。

### 12. &nbsp; Ruby 环境

1. 下载并安装 [Ruby](https://www.ruby-lang.org/en/documentation/installation/)。
2. 在仓库根目录下的 `codes/ruby/chapter_sorting` 文件夹中，执行 `ruby bubble_sort.rb` 运行冒泡排序示例。

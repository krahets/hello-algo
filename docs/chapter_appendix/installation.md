# 编程环境安装

## 安装 IDE

推荐使用开源、轻量的 VS Code 作为本地集成开发环境（IDE）。访问 [VS Code 官网](https://code.visualstudio.com/)，根据操作系统选择相应版本的 VS Code 进行下载和安装。

![从官网下载 VS Code](installation.assets/vscode_installation.png)

VS Code 拥有强大的扩展包生态系统，支持大多数编程语言的运行和调试。以 Python 为例，安装“Python Extension Pack”扩展包之后，即可进行 Python 代码调试。安装步骤如下图所示。

![安装 VS Code 扩展包](installation.assets/vscode_extension_installation.png)

## 安装语言环境

### Python 环境

1. 下载并安装 [Miniconda3](https://docs.conda.io/en/latest/miniconda.html) ，需要 Python 3.10 或更新版本。
2. 在 VS Code 的插件市场中搜索 `python` ，安装 Python Extension Pack 。
3. （可选）在命令行输入 `pip install black` ，安装代码格式化工具。

### C/C++ 环境

1. 安装支持 C++20 的编译器。

    - Windows 通过 [MSYS2](https://www.msys2.org/) 安装 MinGW-w64 UCRT64 GCC（在 MSYS2 UCRT64 终端执行 `pacman -S mingw-w64-ucrt-x86_64-gcc`），并将 `C:\msys64\ucrt64\bin` 加入系统 `PATH`（参考 [VS Code 官方 MinGW 教程](https://code.visualstudio.com/docs/cpp/config-mingw)）。
    - macOS 在终端执行 `xcode-select --install`。
    - Ubuntu 在终端执行 `sudo apt install build-essential`。

2. 在 VS Code 的插件市场中搜索 `C/C++`，安装 Microsoft 提供的 C/C++ 扩展。
3. 在 VS Code 中打开 `codes/cpp` 文件夹，然后打开任意包含 `main` 函数的 `.cpp` 文件（例如 `chapter_array_and_linkedlist/array.cpp`）。
4. 执行“运行生成任务”（Run Build Task，快捷键 `Ctrl + Shift + B`，macOS 为 `Cmd + Shift + B`），按预设的 C++20 任务完成编译，在同目录生成可执行文件。
5. 在 VS Code 终端中运行生成的程序。以 `chapter_array_and_linkedlist/array.cpp` 为例，Windows 运行 `.\chapter_array_and_linkedlist\array.exe`，macOS 和 Linux 运行 `./chapter_array_and_linkedlist/array`。

### Java 环境

1. 下载并安装 [OpenJDK](https://jdk.java.net/)（版本需满足 > JDK 9）。
2. 在 VS Code 的插件市场中搜索 `java` ，安装 Extension Pack for Java 。

### C# 环境

1. 下载并安装 [.NET 8.0](https://dotnet.microsoft.com/en-us/download) 。
2. 在 VS Code 的插件市场中搜索 `C# Dev Kit` ，安装 C# Dev Kit （[配置教程](https://code.visualstudio.com/docs/csharp/get-started)）。
3. 也可使用 Visual Studio（[安装教程](https://learn.microsoft.com/zh-cn/visualstudio/install/install-visual-studio?view=vs-2022)）。

### Go 环境

1. 下载并安装 [go](https://go.dev/dl/) 。
2. 在 VS Code 的插件市场中搜索 `go` ，安装 Go 。
3. 按快捷键 `Ctrl + Shift + P` 呼出命令栏，输入 go ，选择 `Go: Install/Update Tools` ，全部勾选并安装即可。

### Swift 环境

1. 下载并安装 [Swift](https://www.swift.org/download/) 。
2. 在 VS Code 的插件市场中搜索 `swift` ，安装 [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=swiftlang.swift-vscode) 。

### JavaScript 环境

1. 下载并安装 [Node.js](https://nodejs.org/en/) 。
2. （可选）在 VS Code 的插件市场中搜索 `Prettier` ，安装代码格式化工具。

### TypeScript 环境

1. 同 JavaScript 环境安装步骤。
2. 安装 [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation) 。
3. 在 VS Code 的插件市场中搜索 `typescript` ，安装 [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors) 。

### Dart 环境

1. 下载并安装 [Dart](https://dart.dev/get-dart) 。
2. 在 VS Code 的插件市场中搜索 `dart` ，安装 [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code) 。

### Rust 环境

1. 下载并安装 [Rust](https://www.rust-lang.org/tools/install) 。
2. 在 VS Code 的插件市场中搜索 `rust` ，安装 [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer) 。

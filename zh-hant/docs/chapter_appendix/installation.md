# 安裝程式開發環境

## 安裝 IDE

建議使用輕量、開源的 VS Code 作為本機的整合開發環境（IDE）。請前往 [VS Code 官網](https://code.visualstudio.com/)，依照您的作業系統下載並安裝對應版本。

![從官網下載 VS Code](installation.assets/vscode_installation.png)

VS Code 有豐富的擴充套件，可執行大多數程式語言寫成的程式，也能為這些程式除錯。以 Python 為例，安裝「Python Extension Pack」擴充套件組後，就能為 Python 程式除錯。安裝步驟如下圖所示。

![安裝 VS Code 擴充套件組](installation.assets/vscode_extension_installation.png)

## 安裝各語言的開發環境

### Python 環境

1. 下載並安裝 [Miniconda3](https://docs.conda.io/en/latest/miniconda.html)。Python 版本須為 3.10 或更新版本。
2. 在 VS Code 的擴充套件市集中搜尋 `python`，並安裝 Python Extension Pack。
3. （選用）在命令列輸入 `pip install black`，安裝程式碼格式化工具。

### C/C++ 環境

1. 安裝支援 C++20 的編譯器。

    - Windows 透過 [MSYS2](https://www.msys2.org/) 安裝 MinGW-w64 UCRT64 GCC（在 MSYS2 UCRT64 終端機執行 `pacman -S mingw-w64-ucrt-x86_64-gcc`），並將 `C:\msys64\ucrt64\bin` 加入系統 `PATH`（參考 [VS Code 官方 MinGW 教學](https://code.visualstudio.com/docs/cpp/config-mingw)）。
    - macOS 在終端機執行 `xcode-select --install`。
    - Ubuntu 在終端機執行 `sudo apt install build-essential`。

2. 在 VS Code 的擴充套件市集中搜尋 `C/C++`，並安裝 Microsoft 的 C/C++ 擴充套件。
3. 在 VS Code 中開啟 `zh-hant/codes/cpp` 資料夾，再開啟任一個包含 `main` 函式的 `.cpp` 檔案（例如 `chapter_array_and_linkedlist/array.cpp`）。
4. 執行「執行建置工作」（Run Build Task，快速鍵 `Ctrl + Shift + B`，macOS 為 `Cmd + Shift + B`），以預設的 C++20 工作完成編譯，並在同一個資料夾產生可執行檔。
5. 在 VS Code 終端機中執行產生的程式。以 `chapter_array_and_linkedlist/array.cpp` 為例，Windows 執行 `.\chapter_array_and_linkedlist\array.exe`，macOS 與 Linux 執行 `./chapter_array_and_linkedlist/array`。

### Java 環境

1. 下載並安裝 [OpenJDK](https://jdk.java.net/18/)，版本須高於 JDK 9。
2. 在 VS Code 的擴充套件市集中搜尋 `java`，並安裝 Extension Pack for Java。

### C# 環境

1. 下載並安裝 [.NET 8.0](https://dotnet.microsoft.com/en-us/download)。
2. 在 VS Code 的擴充套件市集中搜尋 `C# Dev Kit`，並安裝 C# Dev Kit（[設定教學](https://code.visualstudio.com/docs/csharp/get-started)）。
3. 也可以使用 Visual Studio（[安裝教學](https://learn.microsoft.com/zh-tw/visualstudio/install/install-visual-studio?view=vs-2022)）。

### Go 環境

1. 下載並安裝 [Go](https://go.dev/dl/)。
2. 在 VS Code 的擴充套件市集中搜尋 `go`，並安裝 Go。
3. 按下快速鍵 `Ctrl + Shift + P` 開啟命令選擇區，輸入 go，選取 `Go: Install/Update Tools`，再勾選所有工具並安裝。

### Swift 環境

1. 下載並安裝 [Swift](https://www.swift.org/download/)。
2. 在 VS Code 的擴充套件市集中搜尋 `swift`，並安裝 [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=sswg.swift-lang)。

### JavaScript 環境

1. 下載並安裝 [Node.js](https://nodejs.org/en/)。
2. （選用）在 VS Code 的擴充套件市集中搜尋 `Prettier`，並安裝這個程式碼格式化工具。

### TypeScript 環境

1. 依照 JavaScript 環境的安裝步驟操作。
2. 安裝 [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation)。
3. 在 VS Code 的擴充套件市集中搜尋 `typescript`，並安裝 [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors)。

### Dart 環境

1. 下載並安裝 [Dart](https://dart.dev/get-dart)。
2. 在 VS Code 的擴充套件市集中搜尋 `dart`，並安裝 [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code)。

### Rust 環境

1. 下載並安裝 [Rust](https://www.rust-lang.org/tools/install)。
2. 在 VS Code 的擴充套件市集中搜尋 `rust`，並安裝 [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer)。

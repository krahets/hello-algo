---
comments: true
---

# 16.1 &nbsp; 安裝程式開發環境

## 16.1.1 &nbsp; 安裝 IDE

建議使用輕量、開源的 VS Code 作為本機的整合開發環境（IDE）。請前往 [VS Code 官網](https://code.visualstudio.com/)，依照您的作業系統下載並安裝對應版本。

![從官網下載 VS Code](installation.assets/vscode_installation.png){ class="animation-figure" }

<p align="center"> 圖 16-1 &nbsp; 從官網下載 VS Code </p>

VS Code 有豐富的擴充套件，可執行大多數程式語言寫成的程式，也能為這些程式除錯。以 Python 為例，安裝「Python Extension Pack」擴充套件組後，就能為 Python 程式除錯。安裝步驟如圖 16-2 所示。

![安裝 VS Code 擴充套件組](installation.assets/vscode_extension_installation.png){ class="animation-figure" }

<p align="center"> 圖 16-2 &nbsp; 安裝 VS Code 擴充套件組 </p>

## 16.1.2 &nbsp; 安裝各語言的開發環境

### 1. &nbsp; Python 環境

1. 下載並安裝 [Miniconda3](https://docs.conda.io/en/latest/miniconda.html)。Python 版本須為 3.10 或更新版本。
2. 在 VS Code 的擴充套件市集中搜尋 `python`，並安裝 Python Extension Pack。
3. （選用）在命令列輸入 `pip install black`，安裝程式碼格式化工具。

### 2. &nbsp; C/C++ 環境

1. 安裝支援 C++20 的編譯器。

    - Windows 依照 [VS Code 官方教學](https://code.visualstudio.com/docs/cpp/config-mingw#_installing-the-mingw-w64-toolchain) 安裝 MinGW-w64。
    - macOS 在終端機執行 `xcode-select --install`。
    - Ubuntu 在終端機執行 `sudo apt install build-essential`。

2. 在 VS Code 的擴充套件市集中搜尋 `C/C++`，並安裝 Microsoft 提供的 C/C++ 擴充套件。

### 3. &nbsp; Java 環境

1. 從 [Eclipse Temurin](https://adoptium.net/temurin/releases/) 下載並安裝 JDK 17。
2. 在 VS Code 的擴充套件市集中搜尋 `java`，並安裝 Extension Pack for Java。

### 4. &nbsp; C# 環境

1. 下載並安裝 [.NET 8.0](https://dotnet.microsoft.com/en-us/download)。
2. 在 VS Code 的擴充套件市集中搜尋 `C# Dev Kit`，並安裝 C# Dev Kit（[設定教學](https://code.visualstudio.com/docs/csharp/get-started)）。
3. 也可以使用 Visual Studio（[安裝教學](https://learn.microsoft.com/zh-tw/visualstudio/install/install-visual-studio?view=vs-2022)）。

### 5. &nbsp; Go 環境

1. 下載並安裝 [Go](https://go.dev/dl/)。
2. 在 VS Code 的擴充套件市集中搜尋 `go`，並安裝 Go。
3. 按下快速鍵 `Ctrl + Shift + P` 開啟命令選擇區，輸入 go，選取 `Go: Install/Update Tools`，再勾選所有工具並安裝。

### 6. &nbsp; Swift 環境

1. 下載並安裝 [Swift](https://www.swift.org/download/)。
2. 在 VS Code 的擴充套件市集中搜尋 `swift`，並安裝 [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=swiftlang.swift-vscode)。

### 7. &nbsp; JavaScript 環境

1. 下載並安裝 [Node.js](https://nodejs.org/en/)。
2. （選用）在 VS Code 的擴充套件市集中搜尋 `Prettier`，並安裝這個程式碼格式化工具。

### 8. &nbsp; TypeScript 環境

1. 依照 JavaScript 環境的安裝步驟操作。
2. 安裝 [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation)。
3. 在 VS Code 的擴充套件市集中搜尋 `typescript`，並安裝 [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors)。

### 9. &nbsp; Dart 環境

1. 下載並安裝 [Dart](https://dart.dev/get-dart)。
2. 在 VS Code 的擴充套件市集中搜尋 `dart`，並安裝 [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code)。

### 10. &nbsp; Rust 環境

1. 下載並安裝 [Rust](https://www.rust-lang.org/tools/install)。
2. 在 VS Code 的擴充套件市集中搜尋 `rust`，並安裝 [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer)。

### 11. &nbsp; Kotlin 環境

1. 依照 Java 環境的步驟安裝 JDK，再安裝 [Kotlin 命令列編譯器](https://kotlinlang.org/docs/command-line.html)。
2. 在儲存庫根目錄下的 `zh-hant/codes/kotlin/chapter_sorting` 資料夾中，執行 `kotlinc bubble_sort.kt -include-runtime -d sort.jar` 編譯氣泡排序範例，再以 `java -jar sort.jar` 執行範例。

### 12. &nbsp; Ruby 環境

1. 下載並安裝 [Ruby](https://www.ruby-lang.org/en/documentation/installation/)。
2. 在儲存庫根目錄下的 `zh-hant/codes/ruby/chapter_sorting` 資料夾中，以 `ruby bubble_sort.rb` 執行氣泡排序範例。

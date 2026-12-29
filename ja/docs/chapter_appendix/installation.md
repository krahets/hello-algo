---
comments: true
---

# 16.1 &nbsp; 開発環境のセットアップ

## 16.1.1 &nbsp; IDE のインストール

手元のコンピュータで使う統合開発環境（IDE）には、オープンソースで軽量な VS Code をおすすめします。[VS Code の公式サイト](https://code.visualstudio.com/)で、お使いの OS に合った版をダウンロードし、インストールしてください。

![VS Code 公式サイトのダウンロード画面](installation.assets/vscode_installation.png){ class="animation-figure" }

<p align="center"> 図 16-1 &nbsp; VS Code 公式サイトのダウンロード画面 </p>

VS Code には豊富な拡張機能があり、ほとんどのプログラミング言語でコードを実行したりデバッグしたりできます。たとえば Python のコードは、拡張機能パック「Python Extension Pack」をインストールするとデバッグできます。インストール手順を図 16-2 に示します。

![VS Code に拡張機能パックをインストールする手順](installation.assets/vscode_extension_installation.png){ class="animation-figure" }

<p align="center"> 図 16-2 &nbsp; VS Code に拡張機能パックをインストールする手順 </p>

## 16.1.2 &nbsp; 言語別の環境設定

### 1. &nbsp; Python の環境

1. [Miniconda3](https://docs.conda.io/en/latest/miniconda.html) をダウンロードしてインストールします。Python 3.10 以降が必要です。
2. VS Code の拡張機能マーケットプレースで `python` を検索し、Python Extension Pack をインストールします。
3. （任意）コマンドラインで `pip install black` を実行し、コードの書式を整えるフォーマッターをインストールします。

### 2. &nbsp; C/C++ の環境

1. C++20 に対応したコンパイラをインストールします。

    - Windows では [VS Code の公式ガイド](https://code.visualstudio.com/docs/cpp/config-mingw#_installing-the-mingw-w64-toolchain)に従って MinGW-w64 をインストールします。
    - macOS ではターミナルで `xcode-select --install` を実行します。
    - Ubuntu では `sudo apt install build-essential` を実行します。

2. VS Code の拡張機能マーケットプレースで `C/C++` を検索し、Microsoft の C/C++ 拡張機能をインストールします。

### 3. &nbsp; Java の環境

1. [Eclipse Temurin](https://adoptium.net/temurin/releases/) から JDK 17 をダウンロードしてインストールします。
2. VS Code の拡張機能マーケットプレースで `java` を検索し、Extension Pack for Java をインストールします。

### 4. &nbsp; C# の環境

1. [.NET 8.0](https://dotnet.microsoft.com/en-us/download) をダウンロードしてインストールします。
2. VS Code の拡張機能マーケットプレースで `C# Dev Kit` を検索し、C# Dev Kit をインストールします（[設定手順](https://code.visualstudio.com/docs/csharp/get-started)）。
3. Visual Studio も利用できます（[インストール手順](https://learn.microsoft.com/ja-jp/visualstudio/install/install-visual-studio?view=vs-2022)）。

### 5. &nbsp; Go の環境

1. [Go](https://go.dev/dl/) をダウンロードしてインストールします。
2. VS Code の拡張機能マーケットプレースで `go` を検索し、Go 拡張機能をインストールします。
3. `Ctrl + Shift + P` でコマンドパレットを開き、go と入力して `Go: Install/Update Tools` を選びます。すべての項目にチェックを入れてインストールします。

### 6. &nbsp; Swift の環境

1. [Swift](https://www.swift.org/download/) をダウンロードしてインストールします。
2. VS Code の拡張機能マーケットプレースで `swift` を検索し、[Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=swiftlang.swift-vscode) をインストールします。

### 7. &nbsp; JavaScript の環境

1. [Node.js](https://nodejs.org/en/) をダウンロードしてインストールします。
2. （任意）VS Code の拡張機能マーケットプレースで `Prettier` を検索し、コードフォーマッターをインストールします。

### 8. &nbsp; TypeScript の環境

1. まず、JavaScript の環境と同じ手順でセットアップします。
2. [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation) をインストールします。
3. VS Code の拡張機能マーケットプレースで `typescript` を検索し、[Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors) をインストールします。

### 9. &nbsp; Dart の環境

1. [Dart](https://dart.dev/get-dart) をダウンロードしてインストールします。
2. VS Code の拡張機能マーケットプレースで `dart` を検索し、[Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code) 拡張機能をインストールします。

### 10. &nbsp; Rust の環境

1. [Rust](https://www.rust-lang.org/tools/install) をダウンロードしてインストールします。
2. VS Code の拡張機能マーケットプレースで `rust` を検索し、[rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer) をインストールします。

### 11. &nbsp; Kotlin の環境

1. Java の環境と同じ手順で JDK をインストールしてから、[Kotlin のコマンドラインコンパイラ](https://kotlinlang.org/docs/command-line.html)をインストールします。
2. リポジトリのルートから `ja/codes/kotlin/chapter_sorting` に移動します。`kotlinc bubble_sort.kt -include-runtime -d sort.jar` でバブルソートのサンプルをコンパイルし、`java -jar sort.jar` で実行します。

### 12. &nbsp; Ruby の環境

1. [Ruby](https://www.ruby-lang.org/en/documentation/installation/) をダウンロードしてインストールします。
2. リポジトリのルートから `ja/codes/ruby/chapter_sorting` に移動し、`ruby bubble_sort.rb` でバブルソートのサンプルを実行します。

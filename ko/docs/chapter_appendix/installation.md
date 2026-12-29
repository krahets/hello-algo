# 프로그래밍 환경 설정

## IDE 설치

로컬 통합 개발 환경(IDE)으로는 가벼운 오픈 소스 도구인 VS Code를 권장한다. [VS Code 공식 웹사이트](https://code.visualstudio.com/)에서 운영 체제에 맞는 버전을 내려받아 설치한다.

![공식 웹사이트에서 VS Code 내려받기](installation.assets/vscode_installation.png)

VS Code는 확장 팩 생태계가 잘 갖춰져 있어 대부분의 프로그래밍 언어로 작성한 코드를 실행하고 디버깅할 수 있다. 예를 들어 “Python Extension Pack”을 설치하면 Python 코드를 디버깅할 수 있다. 설치 순서는 아래 그림과 같다.

![VS Code 확장 팩 설치](installation.assets/vscode_extension_installation.png)

## 언어별 개발 환경 설치

### Python 환경

1. [Miniconda3](https://docs.conda.io/en/latest/miniconda.html)를 내려받아 설치한다. Python은 3.10 이상이어야 한다.
2. VS Code 확장 마켓플레이스에서 `python`을 검색해 Python Extension Pack을 설치한다.
3. (선택 사항) 명령줄에 `pip install black`을 입력해 코드 서식 도구를 설치한다.

### C/C++ 환경

1. C++20을 지원하는 컴파일러를 설치한다.

    - Windows에서는 [MSYS2](https://www.msys2.org/)로 MinGW-w64 UCRT64 GCC를 설치하고(MSYS2 UCRT64 터미널에서 `pacman -S mingw-w64-ucrt-x86_64-gcc` 실행) `C:\msys64\ucrt64\bin`을 시스템 `PATH`에 추가한다([VS Code 공식 MinGW 안내](https://code.visualstudio.com/docs/cpp/config-mingw) 참고).
    - macOS에서는 터미널에서 `xcode-select --install`을 실행한다.
    - Ubuntu에서는 `sudo apt install build-essential`을 실행한다.

2. VS Code 확장 마켓플레이스에서 `C/C++`를 검색해 Microsoft의 C/C++ 확장을 설치한다.
3. VS Code에서 `ko/codes/cpp` 폴더를 연 뒤, `main` 함수가 있는 `.cpp` 파일(예를 들어 `chapter_array_and_linkedlist/array.cpp`)을 연다.
4. “빌드 작업 실행”(Run Build Task, 단축키 `Ctrl + Shift + B`, macOS는 `Cmd + Shift + B`)을 실행해 C++20으로 컴파일한다. 같은 폴더에 실행 파일이 생성된다.
5. VS Code 터미널에서 생성된 프로그램을 실행한다. `chapter_array_and_linkedlist/array.cpp`의 경우 Windows에서는 `.\chapter_array_and_linkedlist\array.exe`, macOS와 Linux에서는 `./chapter_array_and_linkedlist/array`를 실행한다.

### Java 환경

1. [OpenJDK](https://jdk.java.net/18/)를 내려받아 설치한다. JDK 9보다 높은 버전이 필요하다.
2. VS Code 확장 마켓플레이스에서 `java`를 검색해 Extension Pack for Java를 설치한다.

### C# 환경

1. [.NET 8.0](https://dotnet.microsoft.com/ko-kr/download)을 내려받아 설치한다.
2. VS Code 확장 마켓플레이스에서 `C# Dev Kit`을 검색해 C# Dev Kit을 설치한다([설정 안내](https://code.visualstudio.com/docs/csharp/get-started)).
3. Visual Studio를 사용해도 된다([설치 안내](https://learn.microsoft.com/ko-kr/visualstudio/install/install-visual-studio?view=vs-2022)).

### Go 환경

1. [Go](https://go.dev/dl/)를 내려받아 설치한다.
2. VS Code 확장 마켓플레이스에서 `go`를 검색해 Go를 설치한다.
3. 단축키 `Ctrl + Shift + P`를 눌러 명령 팔레트를 열고 go를 입력한다. `Go: Install/Update Tools`를 선택한 뒤 모든 항목을 체크해 설치한다.

### Swift 환경

1. [Swift](https://www.swift.org/download/)를 내려받아 설치한다.
2. VS Code 확장 마켓플레이스에서 `swift`를 검색해 [Swift for Visual Studio Code](https://marketplace.visualstudio.com/items?itemName=sswg.swift-lang)를 설치한다.

### JavaScript 환경

1. [Node.js](https://nodejs.org/ko/)를 내려받아 설치한다.
2. (선택 사항) VS Code 확장 마켓플레이스에서 `Prettier`를 검색해 코드 서식 도구를 설치한다.

### TypeScript 환경

1. 먼저 JavaScript 환경의 설치 절차를 따른다.
2. [TypeScript Execute (tsx)](https://github.com/privatenumber/tsx?tab=readme-ov-file#global-installation)를 설치한다.
3. VS Code 확장 마켓플레이스에서 `typescript`를 검색해 [Pretty TypeScript Errors](https://marketplace.visualstudio.com/items?itemName=yoavbls.pretty-ts-errors)를 설치한다.

### Dart 환경

1. [Dart](https://dart.dev/get-dart)를 내려받아 설치한다.
2. VS Code 확장 마켓플레이스에서 `dart`를 검색해 [Dart](https://marketplace.visualstudio.com/items?itemName=Dart-Code.dart-code)를 설치한다.

### Rust 환경

1. [Rust](https://www.rust-lang.org/tools/install)를 내려받아 설치한다.
2. VS Code 확장 마켓플레이스에서 `rust`를 검색해 [rust-analyzer](https://marketplace.visualstudio.com/items?itemName=rust-lang.rust-analyzer)를 설치한다.

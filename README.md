# 本地文本编辑器

这是一个使用 Qt Widgets 的 Windows 桌面应用。它可以打开本地 UTF-8 文件，编辑文本并写回原路径，同时保留 BOM、换行风格和末尾换行。

## 项目地图

| 路径 | 内容 |
| --- | --- |
| [AGENTS.md](AGENTS.md) | 修改前的检查、代码风格、测试与提交约定 |
| [openspec/specs/](openspec/specs/) | 当前行为规格，包括[文本编辑](openspec/specs/text-file-editing/spec.md) |
| [openspec/changes/](openspec/changes/) | 进行中的变更与归档 |
| [src/document.cpp](src/document.cpp) | UTF-8 读取、编码与保存 |
| [src/editorwindow.cpp](src/editorwindow.cpp) | 打开、编辑、保存和关闭的窗口入口 |
| [tests/](tests/) | 文档与窗口回归检查 |
| [CMakeLists.txt](CMakeLists.txt) | 应用构建与 CTest 入口 |

将下面这段指令复制给能读取仓库的 AI：

> 从仓库根目录开始，先读 `AGENTS.md`，再阅读与本次任务对应的 OpenSpec 需求、场景和相关变更。定位实现入口、负责处理该行为的模块以及回归检查。以文本保存为例，请给出保存需求、窗口入口、编码及写回逻辑所在的文件，以及 README 中用于验证该行为的命令。

## Windows 开发环境

- Windows x64 和 Visual Studio 2022，安装「使用 C++ 的桌面开发」工作负载（含 MSVC v143 和 Windows SDK）。
- CMake 3.21 或更高版本，确保 `cmake` 和 `ctest` 可在 PowerShell 中运行。
- Qt 6 的 MSVC 2022 64 位套件，包含 Qt Widgets。启用测试时还需要 Qt Test。

## 配置、构建和运行

在仓库根目录打开 PowerShell。将第一行改为本机 Qt 套件目录，即包含 `bin` 和 `lib` 的目录。

```powershell
$qt = 'C:/Qt/6.8.3/msvc2022_64'
$env:Path = "$qt/bin;$env:Path"
cmake -S . -B .build/build -G 'Visual Studio 17 2022' -A x64 "-DCMAKE_PREFIX_PATH=$qt" -DBUILD_TESTING=ON
cmake --build .build/build --config Release
& ./.build/build/Release/local-text-editor.exe
```

关闭应用后，在同一个 PowerShell 中列出并运行测试。CTest 会以离屏模式运行窗口回归检查。

```powershell
ctest --test-dir .build/build -C Release -N
ctest --test-dir .build/build -C Release --output-on-failure --no-tests=error
```

仅构建应用时，使用独立构建目录并关闭测试。

```powershell
cmake -S . -B .build/app-only -G 'Visual Studio 17 2022' -A x64 "-DCMAKE_PREFIX_PATH=$qt" -DBUILD_TESTING=OFF
cmake --build .build/app-only --config Release
```

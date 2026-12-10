# 开发约定

## 修改前

1. 运行 `git status --short`，检查已有改动并保留与当前任务无关的内容。
2. 查阅 [README.md](README.md) 的构建和测试入口，阅读 [当前文本编辑规格](openspec/specs/text-file-editing/spec.md) 中受影响的需求和场景。
3. 运行 `openspec list --json` 定位相关变更，再阅读 [变更目录](openspec/changes/) 中该变更的 proposal、specs、design 和 tasks。修改行为时同时核对规格和回归测试。

## 模块与代码风格

- [src/document.h](src/document.h) 和 [src/document.cpp](src/document.cpp) 负责文件读取、编码、换行格式和写回。
- [src/editorwindow.cpp](src/editorwindow.cpp) 负责窗口操作、文本编辑状态和错误提示。
- [src/main.cpp](src/main.cpp) 创建应用和主窗口。[tests/checks.cpp](tests/checks.cpp) 包含文档检查和窗口回归检查。
- 沿用相邻代码的写法。类型使用 PascalCase（如 `Document`），函数、局部变量使用 camelCase（如 `readDocument`），窗口成员以 `_` 结尾（如 `editor_`）。使用四个空格缩进，函数定义的左花括号另起一行，控制语句的左花括号与条件同行。文件路径和文本使用 `QString`，磁盘字节使用 `QByteArray`。参照 `src/document.cpp` 中的 `readDocument`。

## 选择回归测试

从修改涉及的需求场景出发，在 `tests/checks.cpp` 中定位对应断言。以修改保存编码为例，先定位「保存时保留文本格式」，再查看 `encodeDocument` 和调用它的 `saveDocument`。验证 BOM、LF/CRLF 和末尾换行的八种组合，并核对保存再打开与保存失败保护。通过 README 中的 CTest 命令运行 `editor-checks`，为缺少覆盖的行为补充断言。

## 提交与交付

每次提交聚焦一个目的，按文件暂存该改动所需的源码、测试和文档。提交前运行 `git diff --cached --name-only` 检查文件清单，再运行 `git diff --cached` 检查内容。标题采用「类型: 摘要」，例如 `fix: 保留 UTF-8 文件末尾换行`。

在交付说明中记录实际执行的命令及结果，区分通过、失败和未执行。失败时记录原因和受影响的场景，未执行时注明原因。例如，针对末尾换行修复，可暂存 `src/document.cpp` 和 `tests/checks.cpp`，核对暂存差异只涉及该行为，再使用上述标题提交。若 `ctest --test-dir .build/build -C Release --output-on-failure --no-tests=error` 实际通过一个测试，则记录「通过 1/1」。若某项检查失败或未执行，请记录其实际状态。

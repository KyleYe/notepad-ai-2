# Design

## Context

根 CMake 工程使用 C++17 和 Qt 6 Widgets。现有检查位于 `.build/checks/`，通过替换 QSaveFile 模拟短写，并引用 Windows 头文件。当前尚无 Git 提交，因此验收需要一个包含源码、测试和说明的可克隆版本。

## Goals / Non-Goals

本次以 Windows、兼容的 C++17 工具链、CMake 3.21+ 和 Qt 6 为可复现环境。GitHub Actions 在 Windows 上复用同一套构建和测试入口。跨平台测试适配与分支保护可在后续变更中决定。

## Decisions

- **文档入口。** README 维护环境依赖、项目地图和可直接执行的命令。根 AGENTS.md 维护开发规则并链接 README 和 OpenSpec。用户可以把“先读根目录 AGENTS.md，再查看本次任务对应的规格和代码”交给任意能读取仓库的 AI。每种工具分别维护规则容易产生版本分歧。
- **代码约定。** 修改前运行 `git status --short` 并阅读相关场景。用仓库中的 Document、readDocument 举例说明类型和函数命名，用相邻生产代码示范缩进、括号与 Qt 类型用法。编码和持久化归 document，窗口交互归 editorwindow。行为调整应同步检查规格与测试。
- **测试入口。** 保留已有检查，将可维护源码移入 tests/，通过根工程的 CTest、BUILD_TESTING 和 add_test 注册。Qt Test 依赖限定于测试构建。迁移时调整相对引用；短写测试已经包含 document.cpp，目标若再次编译该文件会重复定义。README 给出匹配的生成器、构建配置、Qt 路径参数及运行时 DLL 查找方式。
- **Git 交付。** 源码、CMake 配置、测试、OpenSpec 和协作文档随 Git 分发。忽略本地构建树、下载的 Qt 和生成文件。按目的暂存，核对 `git diff --cached`，标题采用 `类型: 摘要`，如 `fix: 保留 UTF-8 文件末尾换行`。测试命令及结果写入交付说明。

- **GitHub Actions。** 将工作流放在 `.github/workflows/`，监听分支 `push` 和 `pull_request` 的 `opened`、`reopened`、`synchronize` 事件。在 Windows runner 上签出待验证的代码，安装 README 所列的 Qt 6.8.3 MSVC 2022 x64 套件，并确保运行时能找到 Qt DLL。沿用 README 的 Visual Studio 2022 x64 生成器、Qt 前缀及 `BUILD_TESTING=ON`，构建 `Release`，再运行 `ctest --test-dir .build/build -C Release --output-on-failure --no-tests=error`。

## Risks / Trade-offs

- 直接忽略 .build/ 会掩盖现有测试。先迁移测试并核对覆盖场景，再建立忽略规则。
- 作者机器的 Qt 路径或旧 CMake 缓存可能掩盖遗漏。使用新的克隆目录和构建目录，按 README 独立指定 Qt 前缀。
- 空测试集可能返回成功。验收时列出发现的测试，并使用 CTest 的 `--no-tests=error` 执行。

## Migration Plan

先整理测试并接入根构建，再用实测命令完成文档、核对跟踪清单并形成 Git 基线。最后克隆该提交、启动应用、运行测试并检查工作区。若发现遗漏，在源仓库修正并重新克隆验证。接入 GitHub Actions 后，检查首次推送和拉取请求创建、更新的运行记录，核对 Release 构建成功且 CTest 实际执行 `editor-checks`。

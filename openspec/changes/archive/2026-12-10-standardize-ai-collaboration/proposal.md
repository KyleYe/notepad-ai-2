# Proposal

## Why

其他开发者克隆仓库后，需要让自己的 AI 从项目文件中找到需求、开发约定和可运行的测试。当前 Git 尚无首次提交，测试源码与本地 Qt 和构建产物同处 `.build/`，仅提交应用源码会遗漏验证所需的文件。

## What Changes

- 在 README 提供项目导航、环境准备、构建、运行、测试命令，以及交给任意 AI 的阅读指令。
- 在根目录 AGENTS.md 统一代码风格、职责划分、规格阅读顺序、测试和提交约定。
- 将可维护的测试移入 Git，通过根 CMake 工程注册 CTest 测试。
- 建立 Git 忽略规则和项目基线，用全新克隆验证文档与测试入口。
- 使用 GitHub Actions 在推送提交或创建、更新拉取请求时自动构建和测试项目。

## Capabilities

### New Capabilities

- `ai-collaboration`：开发者使用自选 AI 从克隆的仓库获取项目上下文，按同一约定修改、验证并提交代码。

### Modified Capabilities

## Impact

涉及根目录文档、Git 跟踪范围、CMake 测试配置、测试源码位置及 GitHub Actions 工作流。测试构建需要 Qt 6 Test，现有文本编辑规格提供回归验收场景。

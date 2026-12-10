# ai-collaboration Specification

## Purpose

让开发者在全新克隆仓库后，可以通过仓库内的说明为自选 AI 提供项目上下文，并能在自己的开发环境中复现构建和测试，按团队约定交付可审查的 Git 提交。

## Requirements

### Requirement: 从仓库发现项目上下文

仓库 SHALL 在根 README 中提供项目用途、主要目录、依赖及 AI 阅读指令，并通过根 AGENTS.md 指向当前规格和进行中的变更。

#### Scenario: 首次使用自选 AI

- **WHEN** 开发者将 README 的阅读指令交给能读取工作区的 AI，并要求定位文本保存需求
- **THEN** AI 可从仓库找到对应的 OpenSpec 场景、文件读写模块和窗口入口，并说明各自职责

### Requirement: 使用一致的开发约定

协作指南 SHALL 给出开始修改前的工作区检查、C++ 命名与排版示例、模块职责以及根据需求场景选择回归测试的方法。

#### Scenario: 修改保存行为

- **WHEN** 开发者要求 AI 调整文件编码处理
- **THEN** AI 可依据指南检查现有改动，定位文档编码逻辑，沿用相邻代码风格，并选择与保存字节格式相关的回归场景

### Requirement: 从干净克隆复现验证

仓库 SHALL 提供可在已安装声明依赖的新环境中执行的配置、构建、启动和测试命令，并通过 Git 提供所需源码与测试输入。

#### Scenario: 独立运行测试

- **WHEN** 开发者在新的克隆目录按 README 构建应用并运行测试
- **THEN** 测试入口发现并执行至少一个实际测试，报告通过或失败，构建和测试完成后 Git 工作区干净

### Requirement: 在 GitHub 自动构建和测试

仓库 SHALL 在提交推送到 GitHub 分支，或拉取请求创建、重新打开、源分支提交更新时，通过 GitHub Actions 在 Windows 上构建项目并运行 CTest。

#### Scenario: 推送提交或更新拉取请求后执行检查

- **WHEN** 开发者向 GitHub 分支推送提交，或创建、重新打开拉取请求，或更新其源分支提交
- **THEN** GitHub Actions 自动配置并构建 Release 版本，执行 `editor-checks`，并在对应运行记录中报告结果

#### Scenario: 构建或测试未通过

- **WHEN** 工作流配置或构建失败、CTest 未发现测试，或任一测试失败
- **THEN** GitHub Actions 将该次检查标记为失败

### Requirement: 按统一规则交付提交

协作指南 SHALL 约定每次提交聚焦一个目的，使用“类型: 摘要”标题，并要求核对暂存差异及在交付说明中记录验证命令和实际结果。

#### Scenario: 准备含本地构建产物的改动

- **WHEN** 开发者准备提交已验证的修复
- **THEN** 暂存内容仅包含该修复所需的源码、测试或文档，标题描述修复目的，交付说明能区分已通过、失败和未执行的检查

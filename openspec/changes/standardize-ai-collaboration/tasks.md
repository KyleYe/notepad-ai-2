# Tasks

## 1. 建立可复现的测试入口

- [x] 1.1 将 .build/checks 中的测试源码迁入 tests/，调整头文件和故障注入引用，在新构建目录编译测试目标并确认无需引用 .build/checks。
- [x] 1.2 在根 CMake 工程接入 CTest，启用测试时注册现有检查；分别配置 BUILD_TESTING=ON 和 OFF，确认前者能列出并运行测试，后者能单独构建应用。
- [x] 1.3 对照 text-file-editing 的四个需求运行回归检查，确认覆盖保存再打开、八种文本格式组合、无效 UTF-8 和保存失败保护，补齐缺失场景。
- [x] 1.4 在 README 写入 Windows 工具链、Qt 组件、可替换的安装路径及配置、构建、启动和测试命令，逐条执行并核对结果。

## 2. 形成团队协作约定

- [x] 2.1 在根 AGENTS.md 写入修改前检查、规格阅读顺序、模块职责、命名与排版示例和测试选择规则，以保存编码任务走查一次并核对引用路径。
- [x] 2.2 在 AGENTS.md 写入单一目的提交、暂存差异检查、标题示例及验证结果记录方式，用一次示例修复核对四项信息是否齐全。
- [x] 2.3 在 README 补齐项目地图和可复制的 AI 阅读指令，按该指令从根目录定位保存需求、对应源码及验证命令。

## 3. 建立 Git 基线并验收

- [x] 3.1 添加 .gitignore 并核对跟踪范围，用 git check-ignore 验证本地 Qt 和构建产物被忽略，再检查源码、测试、文档和规格可正常暂存。
- [x] 3.2 核对 git diff --cached 和暂存文件清单，创建可克隆的基线提交，用 git ls-tree -r --name-only HEAD 检查必要文件齐全。
- [x] 3.3 将该提交克隆到独立目录，仅按 README 配置、构建、启动应用并运行 CTest，确认至少执行一个测试且全部通过，记录命令和结果，最后确认 git status --short 输出为空。

## 4. 接入 GitHub Actions

- [x] 4.1 创建 Windows 工作流，在分支推送及拉取请求创建、重新打开或源分支提交更新时触发。按 README 配置 Qt 和 CMake，启用测试并构建 Release，通过带 `--no-tests=error` 的 CTest 命令执行 `editor-checks`。
- [x] 4.2 核对首次分支推送、创建拉取请求及更新其源分支提交后的 Actions 运行记录，确认各事件触发工作流、Release 构建成功、CTest 实际执行 `editor-checks`，并记录运行链接和测试结果。

### GitHub Actions 验收记录

| 触发事件 | 提交 | Release 构建 | CTest | Actions 运行 |
| --- | --- | --- | --- | --- |
| 首次分支推送 | `2f43847` | 通过 | `editor-checks` 通过 1/1 | [48513878149](https://github.com/KyleYe/notepad-ai-2/actions/runs/48513878149) |
| 创建草稿 PR #1 | `2f43847` | 通过 | `editor-checks` 通过 1/1 | [48513906080](https://github.com/KyleYe/notepad-ai-2/actions/runs/48513906080) |
| 更新 PR #1 的源分支 | `7f96fb2` | 通过 | `editor-checks` 通过 1/1 | [48513972827](https://github.com/KyleYe/notepad-ai-2/actions/runs/48513972827) |
| 更新 PR 源分支时一并触发的分支推送 | `7f96fb2` | 通过 | `editor-checks` 通过 1/1 | [48513962236](https://github.com/KyleYe/notepad-ai-2/actions/runs/48513962236) |

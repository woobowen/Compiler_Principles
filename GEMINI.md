# The GEMINI.md Protocol (Constitution & Genesis)

## 1. 宏观架构与技术栈 (Macro Architecture & Tech Stack)
- **项目名称**: tiger-compiler-26sp (Lab1: Straight-line Program Interpreter)
- **核心语言**: C/C++ (底层锚定 GCC 7.5.0)
- **构建系统**: CMake & Make
- **底层运行环境**: Docker Container (`lyf726/tiger-compiler-env:latest`)
- **宿主环境**: WSL2 (Ubuntu)

## 2. 路径与环境安全铁律 (Path & Environment Protocol)
- **绝对隔离**: 严禁出现任何 Windows 风格的反斜杠路径 (如 `C:\...`) 或 WSL 跨界挂载路径 (如 `/mnt/c/...`)。
- **原生执行**: 必须且只能使用 Linux 原生系统路径（绝对路径）或以 `~/` 开头的相对路径。

## 3. 开发闭环与执行端规约 (The Scout-Mold-Execute Workflow)
- **统筹大脑**: Gemini Web
- **执行端 (打工人)**: 默认 Codex CLI (`openai/codex`)。
- **火力半径限制**: 日常增量开发必须明确传入目标文件路径（如 `src/straightline/slp.cc`），死锁 AI 注意力范围，严防大范围覆盖或连带破坏。
- **工具链降级**: 若遇到前端复杂 DOM 或需浏览器抓取，使用 `xvfb-run -a opencode -m dmxapi/claude-opus-4-6`。严禁让 AI 调用截图工具。

## 4. 核心规范与验证闭环 (Core Conventions & Validation)
- **代码规范**: 所有新代码强制进行合理的 C++ 类型约束，关键业务逻辑强制包含中文注释。
- **落地即测试**: 代码写入后，必须在容器内或挂载目录下执行 `mkdir -p build && cd build && cmake .. && make -j $(nproc)` 进行编译，随后运行 `make gradelab1`。
- **阻断式修复**: 若遇到编译报错，直接将 Traceback 日志喂给执行端 Codex 自动修复。
- **Git 铁律**: 测试通过后必须由人工执行 `git add .` 与 `commit`。提交信息使用中文，格式为 `类型: 描述`。执行全量覆盖或重构前，AI 必须等待人工回复“确认执行”。
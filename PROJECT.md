# PROJECT.md (The Omniscient Ledger)

## 1. 完整状态拓扑 (Macro State Topology)
- **当前阶段**: 零期基建打通与 Lab1 (Straight-line Program Interpreter) 启动阶段。
- **系统生命周期**: Day 1 - 环境容器化、依赖映射建立、核心文档引擎（GEMINI.md, PROJECT.md, CURRENT.md）挂载。

## 2. 全栈工具链与底层配置 (Tech Stack & Toolchain)
- **核心语言**: C++ 
- **构建系统**: CMake (控制全量构建与局部编译)
- **编译器**: GCC 7.5.0 (容器内原生提供，架构兼容性已锚定)
- **调试器**: GDB (支持 VSCode 远程 Attach 断点调试)
- **运行沙盒**: Docker 容器 (`lyf726/tiger-compiler-env:latest`)，本地端口映射 `2222:22` 提供 SSH 隧道。
- **版本控制**: Git (基于 Gitee 仓库的 `lab1` 分支原子化提交)

## 3. 超精细目录/文件结构 (Directory Tree & Responsibilities)
当前聚焦的 `src/straightline/` 模块结构：
- `prog.h` / `prog.cc`: 定义了 Straight-line 语言的 AST (抽象语法树) 节点基类、各种具体的语句 (Stm) 与表达式 (Exp) 派生类，以及用于测试的预设程序。**（不可修改的基石文件）**
- `slp.h` / `slp.cc`: **[高危战区 - 核心开发目标]**。承载直线型程序解释器的核心执行逻辑。必须在此暴露并实现 `maxargs` (计算最大 print 参数) 和 `interp` (实际运行解释器) 的具体逻辑。
- `test_slp.cc`: 测试入口文件，负责构建 AST 并调用 `slp.cc` 暴露的接口进行功能验证。
- `CMakeLists.txt`: 声明项目依赖与编译目标规则。
- `scripts/grade.sh`: 官方自动化评测桩脚本。
- `testdata/`: 存放用于自动化回归测试的样本集。

## 4. 核心逻辑链与数据流向 (Data Flow & Architecture)
- **数据流向 (Data Flow)**: 
  1. `test_slp.cc` 组装 AST 树结构 -> 
  2. 触发 `slp.cc` 中的 `maxargs` 进行深度优先遍历 (DFS) 扫描 `PrintStm` 节点 -> 
  3. 触发 `interp` 函数，维护一个 `Table` 符号表 (Identifier -> Integer)，递归求值表达式 (Exp) 并更新符号表状态，最终输出计算结果。
- **运行架构 (Runtime Protocol)**: 
  WSL2 宿主编写与管理代码 -> 实时映射至 Docker 容器内 `/home/stu/tiger-compiler` -> 容器内执行 `mkdir -p build && cd build && cmake .. && make` 编译生成 `./build/test_slp` -> 容器内执行 `./scripts/grade.sh` 完成测试闭环。

## 5. 版本增量台账 (Delta Log)
- **[2026-03] 初始化**: 拉取 `lab1` 代码，确立双轨流 2.0 架构文档，注入 systemd 代理强行打通 Docker 网络层阻断，容器环境挂载测试。
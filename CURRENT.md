# CURRENT.md (战术实施板)

## 1. 任务清单 (Task Backlog)
- [x] **T0**: 确立项目宪法 (`GEMINI.md`)，注入底层网络代理，完成 `PROJECT.md` 与 `CURRENT.md` 的初始铸模。
- [x] **T1**: 确认 Docker 容器拉取成功，并进入容器内部终端，验证代码挂载路径有效性。
- [x] **T2 [Scout Phase]**: 逆向考察完毕。已锁定 `slp.h` 中 8 处需要补齐的虚函数签名，以及 `slp.cc` 中 6 处语句级别的逻辑空洞。
- [ ] **T3 [Execute Phase]**: 补齐 `src/straightline/slp.h` 中的类型定义 (Type Hinting) 与虚函数声明。
- [ ] **T4 [Execute Phase]**: 填充 `src/straightline/slp.cc` 中的 `MaxArgs` 与 `Interp` 具体实现，完成 AST 的递归求值。
- [ ] **T5**: 在容器内执行 `make gradelab1` 跑通测试用例，并在宿主机打包压缩包准备提交。

## 2. 当前执行路径 (Active Execution Path): T3 -> T4
**当前战术目标**: 注入代码，完成直线型解释器的闭环。

**专业级实施方案 (Implementation Plan)**:
1. **[slp.h] 接口契约注入**:
   - `Exp` 抽象类强制声明: `virtual int MaxArgs() const = 0;` 与 `virtual IntAndTable *InterpExp(Table *t) const = 0;`。
   - `ExpList` 抽象类强制声明: `virtual int MaxArgs() const = 0;`, `virtual int NumExps() const = 0;`, `virtual IntAndTable *Interp(Table *t) const = 0;`。
   - 所有派生类 (`IdExp`, `NumExp`, `OpExp`, `EseqExp`, `PairExpList`, `LastExpList`) 使用 `override` 关键字覆写上述接口。
2. **[slp.cc] 核心逻辑链注入**:
   - `CompoundStm`: `MaxArgs` 取两子节点最大值；`Interp` 串联符号表 ($t_1 \rightarrow t_2 \rightarrow t_3$)。
   - `AssignStm`: 解析右值表达式，并在返回的新 `Table` 中插入 `(id, value)` 映射。
   - `PrintStm`: `MaxArgs` 需比较当前 `exps` 的数量与子表达式内部嵌套的 `MaxArgs`；`Interp` 触发 `exps->Interp(t)` 以执行打印并流转符号表。
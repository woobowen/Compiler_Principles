#include "straightline/slp.h"

#include <iostream>

namespace A {
int A::CompoundStm::MaxArgs() const {
  // 复合语句的最大参数数，取左右子语句中的较大值
  return std::max(stm1->MaxArgs(), stm2->MaxArgs());
}

Table *A::CompoundStm::Interp(Table *t) const {
  // 先解释第一条语句，再把更新后的环境传给第二条语句
  return stm2->Interp(stm1->Interp(t));
}

int A::AssignStm::MaxArgs() const {
  // 赋值语句自身不打印，仅看右值表达式内部是否包含 print
  return exp->MaxArgs();
}

Table *A::AssignStm::Interp(Table *t) const {
  // 先计算右值，再把结果绑定到当前变量名并返回新环境
  IntAndTable *int_and_table = exp->InterpExp(t);
  int value = int_and_table->i;
  return new Table(id, value, t);
}

int A::PrintStm::MaxArgs() const {
  // print 语句的参数个数与子表达式内部最大 print 参数个数取较大值
  return std::max(exps->NumExps(), exps->MaxArgs());
}

Table *A::PrintStm::Interp(Table *t) const {
  // 解释并打印整个表达式列表，返回最终线程化后的环境
  return exps->Interp(t)->t;
}

int IdExp::MaxArgs() const {
  return 0; // should be 0 for none print stm testcase
}

IntAndTable *IdExp::InterpExp(Table *t) const {
  return new IntAndTable(t->Lookup(id), t);
}

int NumExp::MaxArgs() const {
  return 0; // should be 0 for none print stm testcase
}

IntAndTable *NumExp::InterpExp(Table *t) const {
  return new IntAndTable(num, t);
}

int OpExp::MaxArgs() const {
  int args1 = left->MaxArgs();
  int args2 = right->MaxArgs();
  // std::cout << args1 << " " << args2 << std::endl;
  return args1 > args2 ? args1 : args2;
}

IntAndTable *OpExp::InterpExp(Table *t) const {
  IntAndTable *left_res = left->InterpExp(t);
  IntAndTable *right_res = right->InterpExp(left_res->t);
  switch (oper) {
  case PLUS:
    return new IntAndTable(left_res->i + right_res->i, right_res->t);
  case MINUS:
    return new IntAndTable(left_res->i - right_res->i, right_res->t);
  case TIMES:
    return new IntAndTable(left_res->i * right_res->i, right_res->t);
  case DIV:
    return new IntAndTable(left_res->i / right_res->i, right_res->t);
  default: // add default for robustness
    break;
  }
  return nullptr;
}

int EseqExp::MaxArgs() const {
  int args1 = stm->MaxArgs();
  int args2 = exp->MaxArgs();
  return args1 > args2 ? args1 : args2;
}

IntAndTable *EseqExp::InterpExp(Table *t) const {
  Table *t1 = stm->Interp(t);
  return exp->InterpExp(t1);
}

int PairExpList::MaxArgs() const {
  int num1 = exp->MaxArgs();
  int num2 = tail->MaxArgs();
  return num1 > num2 ? num1 : num2;
}

int PairExpList::NumExps() const { return 1 + tail->NumExps(); }

IntAndTable *PairExpList::Interp(Table *t) const {
  IntAndTable *res = exp->InterpExp(t);
  printf("%d ", res->i);
  return tail->Interp(res->t);
}

int LastExpList::MaxArgs() const { return exp->MaxArgs(); }

int LastExpList::NumExps() const { return 1; }

IntAndTable *LastExpList::Interp(Table *t) const {
  IntAndTable *res = exp->InterpExp(t);
  printf("%d\n", res->i);
  return res;
}

int Table::Lookup(const std::string &key) const {
  if (id == key) {
    return value;
  } else if (tail != nullptr) {
    return tail->Lookup(key);
  } else {
    assert(false);
  }
}

Table *Table::Update(const std::string &key, int val) const {
  return new Table(key, val, this);
}
} // namespace A

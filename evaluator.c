#include "evaluator.h"

SExpr *eval_if(SExpr *list, Environment *env);
SExpr *eval_lambda(SExpr *list, Environment *env);
SExpr *eval_define(SExpr *list, Environment *env);
SExpr *apply(SExpr *list, Environment *env);
SExpr *eval_list(SExpr *list, Environment *env){
  const SExpr *first = list->cons.car;
  SExpr *rest = list->cons.cdr;
  if (strcmp(first->string,"if") == 0)
    return eval_if(rest,env);
  if (strcmp(first->string,"lambda") == 0)
    return eval_lambda(rest,env);
  if (strcmp(first->string,"define") == 0)
    return eval_define(rest,env);

  return apply(list, env);
}

SExpr *eval(SExpr *expression, Environment *env) {
  switch (expression->type) {
    case EXPR_NIL:
    case EXPR_INTEGER:
    case EXPR_STRING:
    case EXPR_VOID:
      return expression;
    case EXPR_SYMBOL:
      return env_lookup(expression->string, env);
    case EXPR_CONS:
      return eval_list(expression, env);
    default:
      return NULL;
  }
}

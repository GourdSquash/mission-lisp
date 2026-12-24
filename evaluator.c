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
    case SEXPR_NIL:
    case SEXPR_INTEGER:
    case SEXPR_STRING:
    case SEXPR_VOID:
      return expression;
    case SEXPR_SYMBOL:
      return env_lookup(expression->string, env);
    case SEXPR_CONS:
      return eval_list(expression, env);
    default:
      return NULL;
  }
}

#include "parser.h"
Value *env_lookup(const char *name, Environment *env) {
  while (env) {
    for (Binding *current = env->bindings;current;current=current->next) {
      if (strcmp(name, current->name) == 0) {
        return current->value;
      }
    }
    env = env->parent;
  }
  return NULL;
}

void env_define(char *name, Value *value, Environment *env) {
  Binding *binding = malloc(sizeof *binding);
  binding->name = name;
  binding->value = value;
  binding->next = env->bindings;
  env->bindings = binding;
}

void env_set(const char *name, Value *val, Environment *env);

Value *eval_list(Value *list, Environment *env);

Value *eval(Value *expression, Environment *env) {
  switch (expression->type) {
    case VAL_NIL:
    case VAL_INTEGER:
    case VAL_STRING:
    case VAL_VOID:
      return expression;
    case VAL_SYMBOL:
      return env_lookup(expression->string, env);
    case VAL_CONS:
      return eval_list(expression, env);
    default:
      return NULL;
  }
}

#include "environment.h"

EvalResult *env_lookup(const char *name, Environment *env) {
  while (env) {
    for (Binding *current = env->bindings;current;current=current->next) {
      if (strcmp(name, current->name) == 0) {
        return current->expression;
      }
    }
    env = env->parent;
  }
  return NULL;
}

void env_define(char *name, SExpr *expression, Environment *env) {
  Binding *binding = malloc(sizeof *binding);
  binding->name = name;
  binding->expression = expression;
  binding->next = env->bindings;
  env->bindings = binding;
}

void env_set(const char *name, SExpr *val, Environment *env);


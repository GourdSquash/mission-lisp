#ifndef ENV_H
#define ENV_H
#include <stdio.h>
#include <stdlib.h>
#include "reader.h"
#include "evaluator.h"

typedef struct Binding Binding;
typedef struct Environment Environment;

struct Binding {
  char *name;
  SExpr *expression;
  Binding *next;
};

struct Environment {
  Binding *bindings;
  Environment *parent;
};

EvalResult *env_lookup(const char *name, Environment *env);
#endif

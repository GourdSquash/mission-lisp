#ifndef ENV_H
#define ENV_H
#include <stdio.h>
#include <stdlib.h>
#include "reader.h"
typedef struct Binding Binding;
typedef struct Environment Environment;
struct Binding {
  char *name;
  SExpr *sexpr;
  Binding *next;
};
struct Environment {
  Binding *bindings;
  Environment *parent;
};
#endif

#ifndef PARSER_H
#define PARSER_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "reader.h"
typedef struct Binding Binding;
typedef struct Environment Environment;
struct Binding {
  char *name;
  Value *value;
  Binding *next;
};
struct Environment {
  Binding *bindings;
  Environment *parent;
};
#endif

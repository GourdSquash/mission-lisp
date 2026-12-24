#ifndef EVAL_H
#define EVAL_H
#include <stdio.h>
#include <stdlib.h>
#include "environment.h"
#include "reader.h"
#include "error.h"

typedef struct {
  SExpr sexpr;
  Status status;
  Error error;
} EvalResult;

#endif

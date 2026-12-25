#ifndef EVAL_H
#define EVAL_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "environment.h"
#include "reader.h"
#include "environment.h"
#include "error.h"

typedef struct {
  SExpr *expression;
  Status status;
  Error error;
} EvalResult;

#endif

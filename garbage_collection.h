#ifndef GC_H
#define GC_H

#include <stdio.h>
#include <stdlib.h>
#include "reader.h"

#define PUSH_ROOT(expression) addRoot(&(expression))
#define POP_ROOT(expression) removeRoot(&(expression))

typedef struct Root Root;
typedef struct SExpr SExpr;

struct Root {
  SExpr **location;
  Root *next;
};

SExpr *allocateExpression(SExprType type);

#endif

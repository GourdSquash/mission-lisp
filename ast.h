#ifndef AST
#define AST
#include <stdio.h>
#include <stdlib.h>

typedef enum {
  AST_NUMBER,
  AST_PSEUDOASM,
} ASTType;
typedef struct AST {
  ASTType type;
  union {
    long number;
  };
} AST;

#endif

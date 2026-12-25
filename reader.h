#ifndef READER_H
#define READER_H
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <limits.h>
#include "garbage_collection.h"

typedef struct SExpr SExpr;

typedef enum {
  EXPR_VOID,
  EXPR_NIL,
  EXPR_INTEGER,
  EXPR_SYMBOL,
  EXPR_STRING,
  EXPR_CONS,
} SExprType;

typedef struct {
  int line;
  int col;
  char *source_name;
} SourceLocation;

struct SExpr {
  SExprType type;
  SourceLocation loc;
  SExpr *next;
  bool marked;
  union {
    long integer;
    char *string;
    struct {
      SExpr *car;
      SExpr *cdr;
    }cons;
  };
};

typedef struct {
  const char *source;
  size_t position;
  size_t length;
  SourceLocation loc;
} Reader;

static SExpr *read_expression(Reader *reader);
Reader make_reader(const char *source);
SExpr *read_program(Reader *reader);
void print_expression(SExpr *expression);
#endif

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
typedef struct Value Value;
typedef enum {
  VAL_VOID,
  VAL_NIL,
  VAL_INTEGER,
  VAL_SYMBOL,
  VAL_STRING,
  VAL_CONS,
} ValueType;
typedef struct {
  int line;
  int col;
} SourceLocation;
struct Value {
  ValueType type;
  SourceLocation loc;
  union {
    long integer;
    char *string;
    struct {
      Value *car;
      Value *cdr;
    }cons;
  };
};

typedef struct {
  const char *source;
  size_t position;
  size_t length;
  SourceLocation loc;
} Reader;

static Value *read_expression(Reader *reader);
Reader make_reader(const char *source);
Value *read_program(Reader *reader);
void print_value(Value *value);
#endif

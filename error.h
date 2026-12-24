#ifndef ERROR_H
#define ERROR_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "reader.h"

typedef enum {
  ERROR_READER,
  ERROR_EVALUATOR,
  ERROR_SEMANTIC,
  ERROR_RUNTIME,
  ERROR_SYSTEM,
  ERROR_INTERNAL,
} ErrorCategory;

typedef enum {
  ERR_NONE,

  /* reader */
  ERR_UNEXPECTED_EOF,
  ERR_UNEXPECTED_RPAREN,
  ERR_UNTERMINATED_STRING,
  ERR_INVALID_NUMBER,

  /* evaluator */
  ERR_INVALID_EXPRESSION,
  ERR_INVALID_FORM,
  ERR_WRONG_ARITY,

  /* semantic */
  ERR_UNDEFINED_VARIABLE,
  ERR_UNDEFINED_FUNCTION,
  ERR_DUPLICATE_DEFINITION,

  /* runtime */
  ERR_DIVISION_BY_ZERO,
  ERR_NOT_CALLABLE,
  ERR_INVALID_ARGUMENT,
  ERR_STACK_OVERFLOW,

  /* system */
  ERR_OUT_OF_MEMORY,
  ERR_FILE_OPEN,
  ERR_FILE_WRITE,

  /* internal */
  /* ERR_INVALID_AST, */
  /* ERR_INVALID_IR, */
} ErrorCode;

typedef enum {
  STATUS_OK,
  STATUS_ERROR,
} Status;

typedef struct {
  ErrorCategory category;
  ErrorCode code;
  
  const char *message;

  SourceLocation loc;
  bool has_location;
} Error;
#endif

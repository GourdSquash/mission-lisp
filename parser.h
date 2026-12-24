#ifndef PARSER_H
#define PARSER_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "reader.h"
#include "arena.h"
typedef struct Binding Binding;
typedef struct Environment Environment;

/* AST */
/* typedef enum { */
/*   AST_INTEGER, */
/*   AST_SYMBOL, */
/*   AST_CALL, */
/*   AST_LAMBDA, */
/*   AST_DEFINE, */
/*   AST_IF, */
/* } ASTType; */
/* typedef struct AST AST; */
/* struct AST { */
/*   ASTType type; */
/*   union { */
/*     long integer; */
/*     char *string; */
/*     struct { */
/*       AST *function; */
/*       AST **arguments; */
/*       size_t argument_count; */
/*     } call; */
/*     struct { */
/*       AST *condition; */
/*       AST *consequent; */
/*       AST *alternative; */
/*     } if_expr; */
/*     struct { */
/*       char **parameters; */
/*       size_t parameter_count; */
/*       AST *body; */
/*     }lambda; */
/*   }; */
/* }; */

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

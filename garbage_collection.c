#include "garbage_collection.h"

SExpr *heap_expressions = NULL;
Root *roots = NULL;

SExpr *allocateExpression(SExprType type) {
  SExpr *expression = calloc(1, sizeof(SExpr));
  if (!expression) return NULL;

  expression->type = type;
  expression->marked = false;
  expression->next = heap_expressions;
  heap_expressions = expression;

  return expression;
}

void freeExpression(SExpr *expression){
  switch (expression->type) {
    case EXPR_STRING:
    case EXPR_SYMBOL:
      free(expression->string);
    default:
      break;
  }
  free(expression);
}

void markExpression(SExpr *expression) {
  if (!expression) return;
  if (expression->marked) return;

  switch (expression->type) {
    case EXPR_CONS:
      markExpression(expression->cons.car);
      markExpression(expression->cons.cdr);
      break;
    case EXPR_INTEGER:
    case EXPR_NIL:
    case EXPR_SYMBOL:
    case EXPR_VOID:
    case EXPR_STRING:
      break;
  }
}

void sweep(void) {
  SExpr **current = &heap_expressions;

  while (*current) {
    SExpr *expression = *current;

    if (expression->marked) {
      expression->marked = false;
      current = &expression->next;
    } else {
      *current = expression->next;
      freeExpression(expression);
    }
  }
}

void addRoot(SExpr **location) {
  Root *root = malloc(sizeof(Root));
  if (!root) return;

  root->location = location;
  root->next = roots;
  roots = root;
}

void removeRoot(SExpr **location) {
  Root **current = &roots;

  while (*current) {
    Root *root = *current;

    if (root->location == location) {
      *current = root->next;
      free(root);
      return;
    }
    current = &root->next;
  }
}

void markRoots(void) {
  for (Root *root = roots; root; root = root->next) {
    markExpression(*root->location);
  }
}

void collectGarbage(void) {
  markRoots();
  sweep();
}

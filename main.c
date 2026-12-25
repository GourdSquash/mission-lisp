#include "reader.h"


int main() {
  Reader reader = make_reader("(+ 3 (* 2 1))");
  SExpr *expression = read_program(&reader);
  print_expression(expression);
}


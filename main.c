#include "reader.h"


int main() {
  Reader reader = make_reader("(+ 3 (* 2 1))");
  SExpr *sexpr = read_program(&reader);
  print_sexpr(sexpr);
}


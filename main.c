#include "reader.h"


int main() {
  Reader reader = make_reader("(+ 3 (* 2 1))");
  Value *value = read_program(&reader);
  print_value(value);
}


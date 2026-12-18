#include "reader.h"

Value *allocateValue(ValueType type){
  Value *value = calloc(1, sizeof(Value));
  if (!value) {
    fprintf(stderr,"calloc");
    exit(EXIT_FAILURE);
  }
  value->type = type;
  return value;
}

Value *make_nil(){
  return allocateValue(VAL_NIL);
}
Value *make_integer(long number) {
  Value *value = allocateValue(VAL_INTEGER);
  value->integer = number;
  return value;
}
Value *make_symbol(const char *name){
  Value *value = allocateValue(VAL_SYMBOL);
  value->string = strdup(name);
  if (!value->string) {
    fprintf(stderr,"strdup");
    exit(EXIT_FAILURE);
  }
  return value;
}
Value *make_string(const char *text){
  Value *value = allocateValue(VAL_STRING);
  value->string = strdup(text);
  if (!value->string){
    fprintf(stderr,"strdup");
    exit(EXIT_FAILURE);
  return value;
}

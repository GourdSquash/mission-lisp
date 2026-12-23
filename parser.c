#include "parser.h"
void env_define(const char *name, Value *value, Environment *env);
Value *env_lookup(const char *name, Environment *env);
void env_set(const char *name, Value *val, Environment *env);
Value *eval(Value *expression, Environment *env);

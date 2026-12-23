#include "reader.h"

Value *allocateValue(ValueType type) {
  Value *value = calloc(1, sizeof(Value));
  if (!value) {
    fprintf(stderr, "calloc");
    exit(EXIT_FAILURE);
  }
  value->type = type;
  return value;
}

Value *make_nil() { return allocateValue(VAL_NIL); }
Value *make_integer(long number) {
  Value *value = allocateValue(VAL_INTEGER);
  value->integer = number;
  return value;
}
Value *make_symbol(const char *name) {
  Value *value = allocateValue(VAL_SYMBOL);
  value->string = strdup(name);
  if (!value->string) {
    fprintf(stderr, "strdup");
    exit(EXIT_FAILURE);
  }
  return value;
}
Value *make_string(const char *text) {
  Value *value = allocateValue(VAL_STRING);
  value->string = strdup(text);
  if (!value->string) {
    fprintf(stderr, "strdup");
    exit(EXIT_FAILURE);
  }
  return value;
}

Value *cons(Value *car, Value *cdr) {
  Value *value = allocateValue(VAL_CONS);
  value->cons.car = car;
  value->cons.cdr = cdr;
  return value;
}

Value *list1(Value *a) { return cons(a, make_nil); }
Value *list2(Value *a, Value *b) { return cons(a, list1(b)); }
Value *list3(Value *a, Value *b, Value *c) { return cons(a, list2(b, c)); }
Value *list4(Value *a, Value *b, Value *c, Value *d) {
  return cons(a, list3(b, c, d));
}

Reader make_reader(const char *source) {
  return (Reader){
      .source = source,
      .position = 0,
      .length = strlen(source),
      .loc = {0, 0},
  };
}

static char peek(Reader *reader) {
  if (reader->position >= reader->length)
    return '\0';
  return reader->source[reader->position];
}
static char advance(Reader *reader) {
  if (reader->position >= reader->length)
    return '\0';
  if (reader->source[reader->position] == '\n') {
    reader->loc.line++;
    reader->loc.col = 0;
  } else {
    reader->loc.col++;
  }
  return reader->source[reader->position++];
}

static void skip_whitespace(Reader *reader) {
  while (true) {
    while (isspace((unsigned char)peek(reader)))
      advance(reader);

    if (peek(reader) == ';') {
      while (peek(reader) != '\0' && peek(reader) != '\n') {
        advance(reader);
      }
      continue;
    }
    break;
  }
}
static int is_delimiter(char c) {
  return c == '\0' || isspace((unsigned char)c) || c == '(' || c == ')';
}

static char *read_token(Reader *reader) {
  size_t start = reader->position;
  while (!is_delimiter(peek(reader))) {
    advance(reader);
  }
  size_t length = reader->position - start;
  char *token = malloc(length + 1);
  if (!token) {
    fprintf(stderr, "malloc");
    exit(EXIT_FAILURE);
  }
  memcpy(token, reader->source + start, length);
  token[length] = '\0';
  return token;
}

static Value *read_atom(Reader *reader) {
  char *token = read_token(reader);

  errno = 0;
  char *end;
  long number = strtol(token, &end, 10);

  if (token[0] != '\0' &&
      *end == '\0' &&
      end != token &&
      errno != ERANGE) {
    free(token);
    return make_integer(number);
  }
  if (errno == ERANGE) {
    fprintf(stderr, "integer out of range: %s\n",token);
    exit(EXIT_FAILURE);
  }
  Value *result = make_symbol(token);
  free(token);
  return result;
}

static Value *read_string(Reader *reader) {
  advance(reader);

  size_t capacity = 32;
  size_t length = 0;

  char *buffer = malloc(capacity);
  if (!buffer) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  while (peek(reader) != '"') {
    char c = advance(reader);
    if (c == '\0') {
      perror("unterminated string");
      exit(EXIT_FAILURE);
    }

    if (c == '\\') {
      c = advance(reader);
      switch(c) {
        case 'n':
          c = '\n';
          break;
        case 't':
          c = '\t';
          break;
        case '"':
        case '\\':
          break;
        default:
          perror("unknown string escape");
          exit(EXIT_FAILURE);
      }
    }
    if (length +1 >= capacity) { /* add MAX_INT checking */
      capacity *= 2;

      char *new_buffer = realloc(buffer, capacity);
      if (!new_buffer) {
        perror("realloc");
        free(buffer);
        exit(EXIT_FAILURE);
      }
      buffer = new_buffer;
    }
    buffer[length++] = c;
  }
  advance(reader);

  buffer[length] = '\0';
  Value *result = make_string(buffer);
  free(buffer);
  return result;
}

static Value *read_list(Reader *reader) {
  advance(reader);

  Value *head = make_nil();
  Value *tail = NULL;

  while(1) {
    skip_whitespace(reader);

    char c = peek(reader);
    if (c == '\0') {
      perror("Unterminated list");
      exit(EXIT_FAILURE);
    }
    if (c == ')') {
      advance(reader);
      return head;
    }
    Value *element = read_expression(reader);
    Value *cell = cons(element, make_nil());

    if (tail) {
      tail->cons.cdr = cell;
    } else {
      head = cell;
    }
    tail = cell;
  }
}

static Value *read_quote(Reader *reader) {
  advance(reader);
  Value *expression = read_expression(reader);
  return list2(
      make_symbol("quote"),
      expression
      );
}
static Value *read_expression(Reader *reader) {
  skip_whitespace(reader);
  char c = peek(reader);
  if (c == '\0') {
    perror("Unexpected end of input");
    exit(EXIT_FAILURE);
  }
  if (c == '(') return read_list(reader);
  if (c == ')') {
    perror("Unexpected ')'");
    exit(EXIT_FAILURE);
  }
  if (c == '\'') return read_quote(reader);
  if (c == '"') return read_string(reader);
  return read_atom(reader);
}

Value *read_program(Reader *reader) {
  Value *head = make_nil();
  Value *tail = NULL;
  while (1) {
    skip_whitespace(reader);
    if (peek(reader) == '\0') return head;
    Value *expression = read_expression(reader);
    Value *cell = cons(expression, make_nil());
    if (tail) {
      tail->cons.cdr = cell;
    } else {
      head = cell;
    }
    tail = cell;
  }
}

void print_value(Value *value) {
  switch(value->type) {
    case VAL_NIL:
      printf("()");
      break;
    case VAL_INTEGER:
      printf("%ld", value->integer);
      break;
    case VAL_SYMBOL:
      printf("%s",value->string);
      break;
    case VAL_STRING:
      printf("\"%s\"", value->string);
      break;
    case VAL_CONS: {
                     printf("(");
                     Value *current = value;
                     while(current->type == VAL_CONS) {
                       print_value(current->cons.car);
                       current = current->cons.cdr;
                       if (current->type == VAL_CONS) printf(" ");
                     }
                     if (current->type != VAL_NIL) {
                       printf(" . ");
                       print_value(current);
                     }
                     printf(")");
                     break;
                   }

  }
}

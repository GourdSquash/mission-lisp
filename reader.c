#include "reader.h"

SExpr *allocateSExpr(SExprType type) {
  SExpr *sexpr = calloc(1, sizeof(SExpr));
  if (!sexpr) {
    fprintf(stderr, "calloc");
    exit(EXIT_FAILURE);
  }
  sexpr->type = type;
  return sexpr;
}

SExpr *make_nil() { return allocateSExpr(SEXPR_NIL); }
SExpr *make_integer(long number) {
  SExpr *sexpr = allocateSExpr(SEXPR_INTEGER);
  sexpr->integer = number;
  return sexpr;
}
SExpr *make_symbol(const char *name) {
  SExpr *sexpr = allocateSExpr(SEXPR_SYMBOL);
  sexpr->string = strdup(name);
  if (!sexpr->string) {
    fprintf(stderr, "strdup");
    exit(EXIT_FAILURE);
  }
  return sexpr;
}
SExpr *make_string(const char *text) {
  SExpr *sexpr = allocateSExpr(SEXPR_STRING);
  sexpr->string = strdup(text);
  if (!sexpr->string) {
    fprintf(stderr, "strdup");
    exit(EXIT_FAILURE);
  }
  return sexpr;
}

SExpr *cons(SExpr *car, SExpr *cdr) {
  SExpr *sexpr = allocateSExpr(SEXPR_CONS);
  sexpr->cons.car = car;
  sexpr->cons.cdr = cdr;
  return sexpr;
}

SExpr *list1(SExpr *a) { return cons(a, make_nil); }
SExpr *list2(SExpr *a, SExpr *b) { return cons(a, list1(b)); }
SExpr *list3(SExpr *a, SExpr *b, SExpr *c) { return cons(a, list2(b, c)); }
SExpr *list4(SExpr *a, SExpr *b, SExpr *c, SExpr *d) {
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

static SExpr *read_atom(Reader *reader) {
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
  SExpr *result = make_symbol(token);
  free(token);
  return result;
}

static SExpr *read_string(Reader *reader) {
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
  SExpr *result = make_string(buffer);
  free(buffer);
  return result;
}

static SExpr *read_list(Reader *reader) {
  advance(reader);

  SExpr *head = make_nil();
  SExpr *tail = NULL;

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
    SExpr *element = read_expression(reader);
    SExpr *cell = cons(element, make_nil());

    if (tail) {
      tail->cons.cdr = cell;
    } else {
      head = cell;
    }
    tail = cell;
  }
}

static SExpr *read_quote(Reader *reader) {
  advance(reader);
  SExpr *expression = read_expression(reader);
  return list2(
      make_symbol("quote"),
      expression
      );
}
static SExpr *read_expression(Reader *reader) {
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

SExpr *read_program(Reader *reader) {
  SExpr *head = make_nil();
  SExpr *tail = NULL;
  while (1) {
    skip_whitespace(reader);
    if (peek(reader) == '\0') return head;
    SExpr *expression = read_expression(reader);
    SExpr *cell = cons(expression, make_nil());
    if (tail) {
      tail->cons.cdr = cell;
    } else {
      head = cell;
    }
    tail = cell;
  }
}

void print_sexpr(SExpr *sexpr) {
  switch(sexpr->type) {
    case SEXPR_NIL:
      printf("()");
      break;
    case SEXPR_INTEGER:
      printf("%ld", sexpr->integer);
      break;
    case SEXPR_SYMBOL:
      printf("%s",sexpr->string);
      break;
    case SEXPR_STRING:
      printf("\"%s\"", sexpr->string);
      break;
    case SEXPR_CONS: {
                     printf("(");
                     SExpr *current = sexpr;
                     while(current->type == SEXPR_CONS) {
                       print_sexpr(current->cons.car);
                       current = current->cons.cdr;
                       if (current->type == SEXPR_CONS) printf(" ");
                     }
                     if (current->type != SEXPR_NIL) {
                       printf(" . ");
                       print_sexpr(current);
                     }
                     printf(")");
                     break;
                   }

  }
}

#ifndef ARENA_H
#define ARENA_H
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
typedef struct ArenaBlock {
  struct ArenaBlock *next;
  size_t capacity;
  size_t offset;
  unsigned char *data;
} ArenaBlock;
typedef struct {
  ArenaBlock *current;
  ArenaBlock *first;
  size_t block_size;
} Arena;
#endif

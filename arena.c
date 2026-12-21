#include "arena.h"
static bool alignForward(size_t value, size_t alignment, size_t *result){
  if (alignment == 0) return false;
  size_t remainder = value % alignment;
  size_t padding = remainder == 0 ? 0 : alignment - remainder;

  if (value > SIZE_MAX - padding) return false;
  *result = value + padding;
  return true;
}

static ArenaBlock *arenaBlockCreate(size_t capacity) {
  if (capacity > SIZE_MAX - sizeof(ArenaBlock)) return NULL;

  ArenaBlock *block = malloc(sizeof(ArenaBlock) + capacity);
  if (!block) return NULL;

  block->next = NULL;
  block->capacity = capacity;
  block->offset = 0;

  return block;
}

Arena arenaCreate(size_t block_size) {
  Arena arena = {0};

  if (block_size == 0) {
    return arena;
  }
  ArenaBlock *block = arenaBlockCreate(block_size);
  if (!block)
    return arena;

  arena.first = block;
  arena.current = block;
  arena.block_size = block_size;
  return arena;
}

void *arenaAlloc(Arena *arena, size_t size, size_t alignment) {
  if (!arena || !arena->current) return NULL;

  ArenaBlock *block = arena->current;
  size_t aligned_offset;
  if (!alignForward(block->offset, alignment, &aligned_offset)) return NULL;

  if (aligned_offset > block->capacity || size > block->capacity - aligned_offset) {
    size_t new_capacity = arena->block_size;
    if (size > SIZE_MAX - alignment) return NULL;
    size_t required = size + alignment;
    if (new_capacity < required) new_capacity = required;
    ArenaBlock *new_block = arenaBlockCreate(new_capacity);
    if (!new_block) return NULL;

    block->next = new_block;
    arena->current = new_block;

    block = new_block;

    if (!alignForward(block->offset, alignment, &aligned_offset)) return NULL;
  }
  if (aligned_offset > block->capacity || size > block->capacity - aligned_offset) return NULL;
  void *result = block->data + aligned_offset;
  block->offset = aligned_offset + size;
  return result;
}

void arenaDestroy(Arena *arena){
  if (!arena) return;

  ArenaBlock *block = arena->first;

  while (block) {
    ArenaBlock *next = block->next;
    free(block);
    block = next;
  }

  arena->first = NULL;
  arena->current = NULL;
  arena->block_size = 0;
}

void arenaReset (Arena *arena) {
  if (!arena) return;

  for (ArenaBlock *block = arena->first;block;block = block->next) {
    block->offset = 0;
  }
  arena->current = arena->first;
}

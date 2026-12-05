/*
 * arena.h
 *
 * Arena allocator interface.
 */

#ifndef FCUL_ARENA_H
#define FCUL_ARENA_H

#include <math.h>
#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AR_FAIL 0
#define AR_OK 1
#define AR_MAXSIZE (~(size_t)0)

#define KB(n) ((size_t)(n) * 1000)
#define MB(n) ((size_t)(n) * 1000000)
#define GB(n) ((size_t)(n) * 1000000000)

typedef unsigned char byte;
typedef uintptr_t uptr;

typedef struct fcul_arena_t {
  byte *_pool;
  size_t offset, capacity;
  bool dynamic;
} Arena;

#define arH_log(message)                                                       \
  (fprintf(stderr, "line %d, %s: %s\n", __LINE__, __func__, message))

#define arH_nullguard(pointer, message, errcode)                               \
  do {                                                                         \
    if (pointer == NULL) {                                                     \
      arH_log(message);                                                        \
      return errcode;                                                          \
    }                                                                          \
  } while (0)

static inline uptr arH_align(uptr current, uptr alignment) {
  if (alignment == 0 || (alignment - 1) & alignment) {
    arH_log("alignment must be a power of two different than zero");
    exit(1);
  }
  return (current + (alignment - 1)) & ~(alignment - 1);
}

#define ar_init_glob(arena, cap)                                               \
  static byte pool_##arena[cap] = {0};                                         \
  static Arena arena = {                                                       \
      ._pool = pool_##arena, .capacity = cap, .offset = 0, .dynamic = false}

#define ar_init(arena, cap)                                                    \
  static byte pool_##arena[cap] = {0};                                         \
  arena = (Arena) {                                                            \
    ._pool = pool_##arena, .capacity = cap, .offset = 0, .dynamic = false      \
  }

static Arena *ar_dynit(size_t capacity) {
  Arena *arena = (Arena *)malloc(sizeof(Arena));
  if (!arena) {
    arH_log("arena allocation failed");
    return NULL;
  }

  arena->_pool = (byte *)calloc(capacity, 1);
  if (!arena->_pool) {
    arH_log("memory allocation failed");
    free(arena);
    return NULL;
  }

  arena->capacity = capacity;
  arena->offset = 0;
  arena->dynamic = true;
  return arena;
}

static inline void ar_destroy(Arena *arena) {
  if (arena->dynamic) {
    free(arena->_pool);
    free(arena);
  }
}

static void *ar_alloc_raw(Arena *arena, size_t n) {
  arH_nullguard(arena, "NULL pointer", NULL);

  if (arena->capacity - arena->offset < n) {
    arH_log("maximum capacity reached");
    return NULL;
  }

  if (AR_MAXSIZE - (size_t)arena->_pool <= arena->offset) {
    arH_log("allocation overflow");
    return NULL;
  }

  size_t current = (size_t)(arena->_pool + arena->offset);
  arena->offset += n;
  return (void *)current;
}

static void *ar_alloc_align(Arena *arena, size_t n, size_t alignment) {
  arH_nullguard(arena, "NULL pointer", NULL);

  if (alignment == 0 || (alignment - 1) & alignment) {
    arH_log("alignment must be a power of two different than zero");
    return NULL;
  }

  if (AR_MAXSIZE - (size_t)arena->_pool <= arena->offset) {
    arH_log("allocation overflow");
    return NULL;
  }

  uptr current = (uptr)(arena->_pool + arena->offset);
  uptr aligned = arH_align(current, alignment);
  uptr padding = aligned - current;

  if (arena->capacity - arena->offset < padding + n) {
    arH_log("maximum capacity reached");
    return NULL;
  }

  arena->offset += padding + n;
  return (void *)aligned;
}

#define ar_alloc(arena, n, T) ar_alloc_align(arena, (n) * sizeof(T), alignof(T))

static inline int ar_rewind(Arena *arena, size_t n) {
  arH_nullguard(arena, "NULL pointer", AR_FAIL);

  n = arena->offset < n ? arena->offset : n;
  memset(arena->_pool + arena->offset - n, 0, n);
  arena->offset -= n;
  return AR_OK;
}

static inline int ar_clear(Arena *arena) {
  arH_nullguard(arena, "NULL pointer", AR_FAIL);
  memset(arena->_pool, 0, arena->offset);
  arena->offset = 0;
  return AR_OK;
}

static inline void ar_print(const Arena arena) {
  const size_t rows = 23, cols = 33;
  const float div = arena.capacity / (float)(rows * cols);
  const size_t scaled_offset = arena.offset / div;

  printf("Used space: %.2f KB\n", arena.offset / (float)KB(1));
  printf("Remaining capacity: %.2f KB\n\n",
         (arena.capacity - arena.offset) / (float)KB(1));

  size_t k = 0;
  for (size_t i = 0; i < rows; i++) {
    for (size_t j = 0; j < cols; j++) {
      if (j == 0) {
        printf("  |");
      }
      printf(k < scaled_offset ? "o" : "-");
      if (j == cols - 1) {
        puts("|");
      }
      k++;
    }
  }
  puts("");
}

#endif // FCUL_ARENA_H

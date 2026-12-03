/*
 * arena.h
 *
 * Arena allocator interface.
 */

#ifndef FCUL_ARENA_H
#define FCUL_ARENA_H

#include <stdalign.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define AR_FAIL 0
#define AR_OK 1

#define KB(n) (n * 1000)
#define MB(n) (n * 1000000)
#define GB(n) (n * 1000000000)

#define arH_log(message)                                                       \
  (fprintf(stderr, "line %d, %s: %s\n", __LINE__, __FUNCTION__, message))

#define __arH_nullguard(pointer, message, errcode)                             \
  do {                                                                         \
    if (pointer == NULL) {                                                     \
      arH_log(message);                                                        \
      return errcode;                                                          \
    }                                                                          \
  } while (0)

static inline size_t arH_align(size_t current, size_t alignment) {
  return (current + (alignment - 1)) & ~(alignment - 1);
}

typedef unsigned char byte;

typedef struct fcul_arena_t {
  byte *pool;
  size_t offset, capacity;
} ar_arena;

#define ar_init_glob(arena, cap)                                               \
  static byte pool_##arena[cap] = {0};                                         \
  static ar_arena arena = {.pool = pool_##arena, .capacity = cap, .offset = 0}

#define ar_init(arena, cap)                                                    \
  byte pool_##arena[cap] = {0};                                                \
  arena = (ar_arena){.pool = pool_##arena, .capacity = cap, .offset = 0}

static ar_arena *ar_dynit(size_t capacity) {
  ar_arena *arena = (ar_arena *)malloc(sizeof(ar_arena));
  if (!arena) {
    arH_log("arena allocation failed");
    return NULL;
  }

  arena->pool = (byte *)calloc(capacity, 1);
  if (!arena->pool) {
    arH_log("memory allocation failed");
    return NULL;
  }

  arena->capacity = capacity;
  arena->offset = 0;
  return arena;
}

static inline void ar_free(ar_arena *arena) {
  free(arena->pool);
  free(arena);
}

static void *ar_alloc_raw(ar_arena *arena, size_t n) {
  __arH_nullguard(arena, "NULL pointer", NULL);

  if (arena->capacity - arena->offset < n) {
    arH_log("maximum capacity reached");
    return NULL;
  }

  size_t current = (size_t)(arena->pool + arena->offset);
  arena->offset += n;
  return (void *)current;
}

static void *ar_alloc_align(ar_arena *arena, size_t n, size_t alignment) {
  __arH_nullguard(arena, "NULL pointer", NULL);

  if (arena->capacity - arena->offset < n) {
    arH_log("maximum capacity reached");
    return NULL;
  }

  if (alignment == 0 || (alignment - 1) & alignment) {
    arH_log("alignment must be a power of two different than zero");
    return NULL;
  }

  size_t current = (size_t)(arena->pool + arena->offset);
  size_t aligned = arH_align((size_t)current, alignment);
  arena->offset += (aligned - current) + n;
  return (void *)aligned;
}

#define ar_alloc(arena, n, T) ar_alloc_align(arena, n * sizeof(T), alignof(T))

#endif // FCUL_ARENA_H

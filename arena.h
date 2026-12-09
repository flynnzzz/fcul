/*
 * arena.h
 *
 * Arena allocator interface.
 *
 */

#ifndef FCUL_ARENA_H
#define FCUL_ARENA_H

#include <stdalign.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARENA_FAIL 0
#define ARENA_OK 1
#define ARENA_MAXSIZE (~(size_t)0)

#define KB(n) ((size_t)(n) * 1000)
#define MB(n) ((size_t)(n) * 1000000)
#define GB(n) ((size_t)(n) * 1000000000)

typedef unsigned char byte;
typedef uintptr_t uptr;

typedef struct fcul_arena {
  byte *_pool;
  size_t offset, capacity;
  bool dynamic;
} Arena;

#define arenaH_log(message)                                                    \
  (fprintf(stderr, "line %d, %s: %s\n", __LINE__, __func__, message))

#define arenaH_nullguard(pointer, message, errcode)                            \
  do {                                                                         \
    if (pointer == NULL) {                                                     \
      arenaH_log(message);                                                     \
      return errcode;                                                          \
    }                                                                          \
  } while (0)

/*
* Align `current` up to a power of two defined by `alignment`.
*
* *Aborts* the program on failure.
*/
static inline uptr arenaH_align(uptr current, uptr alignment) {
  if (alignment == 0 || (alignment - 1) & alignment) {
    arenaH_log("alignment must be a power of two different than zero");
    exit(1);
  }
  return (current + (alignment - 1)) & ~(alignment - 1);
}

/*
* Initialize an `arena: Arena` variable in global scope
*
* `arena` must not be already declared.
*/
#define arena_init_glob(arena, cap)                                            \
  static byte fcul_glob_pool_##arena[cap] = {0};                                         \
  static Arena arena = {                                                       \
      ._pool = fcul_glob_pool_##arena, .capacity = cap, .offset = 0, .dynamic = false}

/*
* Initialize an `arena: Arena` variable in the local function scope.
*
* `arena` is expected to be already declared.
*/
#define arena_init(arena, cap)                                                 \
  byte fcul_local_pool_##arena[cap] = {0};                                         \
  arena = (Arena) {                                                            \
    ._pool = fcul_local_pool_##arena, .capacity = cap, .offset = 0, .dynamic = false      \
  }

/*
* Initialize an arena dynamically in the heap.
*
* Returns `NULL` on failure.
*/
static Arena *arena_dynit(size_t capacity) {
  Arena *arena = (Arena *)malloc(sizeof(Arena));
  if (!arena) {
    arenaH_log("arena allocation failed");
    return NULL;
  }

  arena->_pool = (byte *)calloc(capacity, 1);
  if (!arena->_pool) {
    arenaH_log("memory allocation failed");
    free(arena);
    return NULL;
  }

  arena->capacity = capacity;
  arena->offset = 0;
  arena->dynamic = true;
  return arena;
}

/*
* `Arena` instance deconstructor.
*/
static inline void arena_destroy(Arena *arena) {
  if (arena->dynamic) {
    free(arena->_pool);
    free(arena);
  }
}

/*
* Allocate `n` bytes from `arena` without alignment.
*
* Returns `NULL` on failure.
*/
static void *arena_alloc_raw(Arena *arena, size_t n) {
  arenaH_nullguard(arena, "NULL pointer", NULL);

  if (arena->capacity - arena->offset < n) {
    arenaH_log("maximum capacity reached");
    return NULL;
  }

  if (ARENA_MAXSIZE - (size_t)arena->_pool <= arena->offset) {
    arenaH_log("allocation overflow");
    return NULL;
  }

  size_t current = (size_t)(arena->_pool + arena->offset);
  arena->offset += n;
  return (void *)current;
}

/*
* Allocate `n` bytes from `arena` with the provided `alignment`.
*
* Returns `NULL` on failure.
*/
static void *arena_alloc_align(Arena *arena, size_t n, size_t alignment) {
  arenaH_nullguard(arena, "NULL pointer", NULL);

  if (alignment == 0 || (alignment - 1) & alignment) {
    arenaH_log("alignment must be a power of two different than zero");
    return NULL;
  }

  if (ARENA_MAXSIZE - (size_t)arena->_pool <= arena->offset) {
    arenaH_log("allocation overflow");
    return NULL;
  }

  uptr current = (uptr)(arena->_pool + arena->offset);
  uptr aligned = arenaH_align(current, alignment);
  uptr padding = aligned - current;

  if (arena->capacity - arena->offset < padding + n) {
    arenaH_log("maximum capacity reached");
    return NULL;
  }

  arena->offset += padding + n;
  return (void *)aligned;
}

/*
* Allocate `n` bytes from `arena` for type `T`.
*
* Returns `NULL` on failure.
*/
#define arena_alloc(arena, n, T)                                               \
  arena_alloc_align(arena, (n) * sizeof(T), alignof(T))

/*
* Free `n` bytes from `arena`.
*
* Warning: this function does not take into account alignment.
*
* Returns `ARENA_FAIL` on failure.
*/
static inline int arena_rewind(Arena *arena, size_t n) {
  arenaH_nullguard(arena, "NULL pointer", ARENA_FAIL);

  n = arena->offset < n ? arena->offset : n;
  memset(arena->_pool + arena->offset - n, 0, n);
  arena->offset -= n;
  return ARENA_OK;
}

/*
* Free all bytes from `arena`.
*
* Returns `ARENA_FAIL` on failure.
*/
static inline int arena_clear(Arena *arena) {
  arenaH_nullguard(arena, "NULL pointer", ARENA_FAIL);
  memset(arena->_pool, 0, arena->offset);
  arena->offset = 0;
  return ARENA_OK;
}

/*
* Print a graphical representation of `arena` to the console.
*/
static inline void arena_print(const Arena arena) {
  const size_t rows = 23, cols = 33;
  const float div = arena.capacity / (float)(rows * cols);
  const size_t scaled_offset = arena.offset / div;

  printf("Used space: %.3f KB\n", arena.offset / (float)KB(1));
  printf("Remaining capacity: %.3f KB\n\n",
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

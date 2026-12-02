#include "arena.h"
#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define ARRAY_SIZE 10

int main() {
  ar_arena arena;
  ar_init(arena, MB(1));

  int *array = ar_alloc(&arena, ARRAY_SIZE, int);

  for (int i = 0; i < ARRAY_SIZE; i++)
    array[i] = 100;

  for (int i = 0; i < ARRAY_SIZE; i++)
    printf("%d ", array[i]);

  puts("");

  float *floating = ar_alloc(&arena, 1, float);
  *floating = 3.14;
  printf("%.2f\n", *floating);

  return 0;
}

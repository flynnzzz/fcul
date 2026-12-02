#include "arena.h"
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define ARRAY_SIZE 10
#define WORD_SIZE 4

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

  ar_arena *dyn_ar = ar_dynit(16);
  char *word = ar_alloc(dyn_ar, WORD_SIZE, char);

  for (int i = 0; i < WORD_SIZE; i++) {
    word[i] = 0xFF;
  }

  printf("int: %d\n", *word);
  printf("word: 0x%x\n", *word);

  ar_free(dyn_ar);

  return 0;
}

#define FCUL_ARRAYLIST_IMPL
#include "arraylist.h"
#include <stdio.h>

al_define(str, char *);
al_define(char, char);
al_define(int, int);
al_define(void, void *);

static inline int int_to_str(char *buff, size_t size, const int item) {
  return snprintf(buff, size, "%d", item);
}
static inline int char_to_str(char *buff, size_t size, const char item) {
  return snprintf(buff, size, "%c", item);
}
static inline int str_to_str(char *buff, size_t size, const char *item) {
  return snprintf(buff, size, "%s", item);
}

int main() {
  int *array = al_init_int();
  al_push_int(&array, 100);
  al_push_int(&array, 200);
  al_print_int(array, int_to_str);

  char **words = al_init_str();
  al_push_str(&words, "hello");
  al_push_str(&words, "world");
  al_print_str(words, str_to_str);

  char *string = al_init_char();
  al_push_char(&string, 'h');
  al_push_char(&string, 'w');
  al_print_char(string, char_to_str);

  void **opaque = al_init_void();
  al_push_void(&opaque, array);
  al_push_void(&opaque, words);
  al_push_void(&opaque, string);
  al_push_void(&opaque, opaque);
  al_print_void(opaque, NULL);

  al_free(array);
  al_free(opaque);
  al_free(words);
  al_free(string);
  return 0;
}

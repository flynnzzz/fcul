#define FCUL_ARRAYLIST_IMPL

#include "arraylist.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

al_define(str, char *);

static inline int str_to_str(char *buf, size_t size, const char *t) {
  return snprintf(buf, size, "%s", t);
}

int main() {
  char **arr = al_init_str();

  al_push_str(&arr, "hello");
  al_push_str(&arr, "world");
  al_print_str(arr, str_to_str);

  al_free(arr);
  return 0;
}

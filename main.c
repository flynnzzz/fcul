#define FCUL_ARRAYLIST_IMPL

#include "arraylist.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

al_define(str, char *);

static int str_to_str(const char *t, char *buf) {
  return snprintf(buf, AL_PRINTBUF, "%s", t);
}

int main() {
  char **arr = al_init_str();

  al_push_str(&arr, "hello");
  al_push_str(&arr, "world");
  al_print_str(arr, str_to_str);

  al_free(arr);
  return 0;
}

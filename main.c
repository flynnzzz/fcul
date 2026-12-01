#define FCUL_ARRAYLIST_IMPL
#include "arraylist.h"

al_define(str, char *);
al_define(char, char);
al_define(int, int);

int main() {
  int *array = al_init_int();
  al_push_int(&array, 100);
  al_push_int(&array, 200);
  al_print_int(array, NULL);

  char **words = al_init_str();
  al_push_str(&words, "hello");
  al_push_str(&words, "world");
  al_print_str(words, NULL);

  char *string = al_init_char();
  al_push_char(&string, 'h');
  al_push_char(&string, 'w');
  al_print_char(string, NULL);

  al_free(array);
  al_free(words);
  al_free(string);
  return 0;
}

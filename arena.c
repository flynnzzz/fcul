#include "arena.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct date {
  int year, month, day;
} date_t;

typedef struct test_data_t {
  const char *schema_name;
  long n_tables, n_cols, n_rows;
  char id[11];
  char *description;
  void *contents;
  double disk_usage;
  date_t date;
} data_t;

static data_t *new_data(ar_arena *arena, const char *name, char id[],
                        date_t date) {
  data_t *new = ar_alloc(arena, 1, data_t);
  new->schema_name = name;
  strncpy(new->id, id, 10);
  new->id[10] = '\0';
  new->date = date;
  new->description = ar_alloc(arena, 200, char);
  new->description = "This is a new schema allocated with an arena allocator";
  new->contents = ar_alloc(arena, KB(1), char);
  return new;
}

int main() {
  ar_arena ar;
  ar_init(ar, MB(1));

  data_t *data[100];
  for (int i = 0; i < 100; i++) {
    data[i] = new_data(&ar, "new_schema", "1234567890", (date_t){2026, 1, 1});
  }

  for (int i = 0; i < 100; i++) {
    printf("%s, %s, %d-%d-%d, %s\n", data[i]->schema_name, data[i]->id,
           data[i]->date.year, data[i]->date.month, data[i]->date.day,
           data[i]->description);
  }
  printf("used: %.2f KB\n", ar.offset / 1000.0f);
  printf("remaining capacity: %.2f KB\n", (ar.capacity - ar.offset) / 1000.0f);

  return 0;
}

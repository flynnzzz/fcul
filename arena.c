#include "arena.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct date_t {
  int year, month, day;
} Date;

typedef struct table_t {
  const char *name;
  char id[11];
  uint16_t n_cols, n_rows;
  Date creation_date;
  char **rows, **columns;
} Table;

typedef struct schema_t {
  const char *schema_name;
  uint16_t n_tables, n_cols, n_rows;
  char id[11];
  char *description;
  Table *tables;
  Date creation_date;
} Schema;

static Table *new_table(ar_arena *arena, const char *name, char id[],
                        Date date) {
  Table *new = ar_alloc(arena, 1, Table);
  new->name = name;
  strncpy(new->id, id, 10);
  new->id[10] = '\0';
  new->creation_date = date;

  return new;
}

static Schema *new_schema(ar_arena *arena, const char *name, char id[],
                          Date date) {
  Schema *new = ar_alloc(arena, 1, Schema);
  new->schema_name = name;

  strncpy(new->id, id, 10);
  new->id[10] = '\0';

  new->creation_date = date;
  new->description = ar_alloc(arena, 200, char);
  new->description = "This is a new schema allocated with an arena allocator";

  new->tables = ar_alloc(arena, 10, Table);
  for (int i = 0; i < 10; i++) {
    new->tables[i] =
        (Table){"New Table", "0987654321", 0, 0, (Date){2026, 1, 1}};
  }
  return new;
}

int main() {
  ar_arena ar;
  ar_init(ar, MB(1));

  Schema *data[100];
  for (int i = 0; i < 100; i++) {
    data[i] = new_schema(&ar, "New Schema", "1234567890", (Date){2026, 1, 1});
  }

  for (int i = 0; i < 100; i++) {
    printf("Schema %d\nSchema Name: %s, ID: %s, Creation Date: %d-%d-%d, %s\n",
           i, data[i]->schema_name, data[i]->id, data[i]->creation_date.year,
           data[i]->creation_date.month, data[i]->creation_date.day,
           data[i]->description);
    puts("Tables:");
    for (int j = 0; j < 10; j++) {
      printf("Table Name: %s, ID: %s, Creation Date: %d-%d-%d\n",
             data[i]->tables[j].name, data[i]->tables[j].id,
             data[i]->tables[j].creation_date.year,
             data[i]->tables[j].creation_date.month,
             data[i]->tables[j].creation_date.day);
    }
    puts("");
  }
  printf("used: %.2f KB\n", ar.offset / 1000.0f);
  printf("remaining capacity: %.2f KB\n", (ar.capacity - ar.offset) / 1000.0f);

  return 0;
}

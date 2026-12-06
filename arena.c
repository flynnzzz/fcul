#include "arena.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ARRAY_SIZE 300

typedef uint64_t u64;

typedef struct date_t {
  int year, month, day;
} Date;

typedef struct table_t {
  const char *name;
  char id[11];
  u64 n_cols, n_rows;
  Date creation_date;
  char **rows, **columns;
} Table;

typedef struct schema_t {
  const char *schema_name;
  u64 n_tables, n_cols, n_rows;
  char id[11];
  char *description;
  Table *tables;
  Date creation_date;
} Schema;

static Table *new_table(Arena *arena, const char *name, char id[], Date date) {
  Table *new = ar_alloc(arena, 1, Table);
  new->name = name;
  strncpy(new->id, id, 10);
  new->id[10] = '\0';
  new->creation_date = date;
  new->rows = ar_alloc(arena, 10, char *);
  new->columns = ar_alloc(arena, 10, char *);

  return new;
}

static Table make_table(Arena *arena, const char *name, char id[], Date date) {
  Table t = (Table){.name = name, .creation_date = date};
  strncpy(t.id, id, 11);
  t.rows = ar_alloc(arena, 10, char *);
  t.columns = ar_alloc(arena, 10, char *);
  return t;
}

static Schema *new_schema(Arena *arena, const char *name, char id[],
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
        make_table(arena, "New Table", "0987654321", (Date){2026, 1, 1});
  }
  return new;
}

static inline void print_table(Table t) {
  printf("Table Name: %s, ID: %s, Creation Date: %d-%d-%d\n", t.name, t.id,
         t.creation_date.year, t.creation_date.month, t.creation_date.day);
}

static inline void print_tables(Schema s) {
  for (int j = 0; j < 10; j++) {
    print_table(s.tables[j]);
  }
  puts("");
}

static inline void print_schema(Schema s) {
  printf("Schema Name: %s, ID: %s, Creation Date: %d-%d-%d, %s\n",
         s.schema_name, s.id, s.creation_date.year, s.creation_date.month,
         s.creation_date.day, s.description);
  print_tables(s);
}

int main() {
  Arena ar;

  ar_init(ar, MB(1));

  Schema *data[ARRAY_SIZE];
  for (int i = 0; i < ARRAY_SIZE; i++) {
    data[i] = new_schema(&ar, "New Schema", "1234567890", (Date){2026, 1, 1});
  }

  printf("Schema %d\n", 90);
  print_schema(*data[90]);
  ar_print(ar);

  ar_rewind(&ar, KB(10));
  puts("\nRewinding 10 KB:");
  ar_print(ar);

  ar_clear(&ar);
  puts("\nClearing:");
  ar_print(ar);

  return 0;
}

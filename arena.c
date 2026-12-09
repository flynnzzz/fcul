#include "arena.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ARRAY_SIZE 300

typedef uint64_t u64;

typedef struct date {
  int year, month, day;
} Date;

typedef struct table {
  const char *name;
  char id[11];
  u64 n_cols, n_rows;
  Date creation_date;
  char **rows, **columns;
} Table;

typedef struct schemat {
  const char *schema_name;
  u64 n_tables, n_cols, n_rows;
  char id[11];
  char *description;
  Table *tables;
  Date creation_date;
} Schema;

static Table make_table(Arena *arena, const char *name, char id[], const Date date) {
  Table t = (Table){.name = name, .creation_date = date};
  strncpy(t.id, id, 11);
  t.rows = arena_alloc(arena, 10, char *);
  t.columns = arena_alloc(arena, 10, char *);
  return t;
}

static Schema make_schema(Arena *arena, const char *name, char id[],
                          const Date date) {
  Schema new = {.schema_name = name,
                .creation_date = date,
                .description =
                    "This is a new schema allocated with an arena allocator"};

  strncpy(new.id, id, 10);
  new.id[10] = '\0';

  new.tables = arena_alloc(arena, 10, Table);
  for (int i = 0; i < 10; i++) {
    new.tables[i] =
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
  Arena arena;
  arena_init(arena, MB(1));

  Schema data[ARRAY_SIZE];
  for (int i = 0; i < ARRAY_SIZE; i++) {
    data[i] = make_schema(&arena, "New Schema", "1234567890", (Date){2026, 1, 1});
  }

  puts("->Example Schema");
  print_schema(data[90]);
  arena_print(arena);

  arena_rewind(&arena, KB(10));
  puts("\nRewinding 10 KB:");
  arena_print(arena);

  arena_clear(&arena);
  puts("\nClearing:");
  arena_print(arena);

  return 0;
}

#include "../../arena.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

// #define AR_DEBUG_LOG
#define TEST(name)                                                             \
  printf("Running %s... ", #name);                                             \
  fflush(stdout);
#define PASS() printf(" > PASSED\n")

typedef struct person_t {
  const char *name, *surname;
  char id[9];
  int age;
  float salary;
} Person;

// size = 40

static inline Person make_person(const char *name, const char *surname) {
  return (Person){name, surname, "12345678", 20, rand()};
}

static inline void print_person(const Person p) {
  printf("%s %s: salary %.2f\n", p.name, p.surname, p.salary);
}

arena_init_glob(Glob, KB(1));
static void test_arena_global_init() {
  TEST("test_arena_global_init");

  assert(Glob.capacity == 1000);
  assert(Glob.offset == 0);

  PASS();
}

static void test_arena_global_alloc() {
  TEST("test_arena_global_alloc");

  int *d = arena_alloc(&Glob, 1, int);
  assert(Glob.offset == 4);
  int *e = arena_alloc(&Glob, 1, int);
  assert(Glob.offset == 8);
  int *f = arena_alloc(&Glob, 1, int);
  assert(Glob.offset == 12);

  *d = 40;
  *e = 50;
  *f = 60;

#ifdef AR_DEBUG_LOG
  printf("global alloc: %d, %d, %d\n", *d, *e, *f);
#endif

  PASS();
}

static void test_arena_stack_init() {
  TEST("test_arena_stack_init");

  Arena stck;
  arena_init(stck, KB(2));
  assert(stck.capacity == 2000);
  assert(stck.offset == 0);

  PASS();
}

static void test_arena_stack_alloc() {
  TEST("test_arena_stack_alloc");

  Arena stck;
  arena_init(stck, KB(2));

  int *d = arena_alloc(&stck, 1, int);
  assert(stck.offset == 4);
  int *e = arena_alloc(&stck, 1, int);
  assert(stck.offset == 8);
  int *f = arena_alloc(&stck, 1, int);
  assert(stck.offset == 12);

  *d = 40;
  *e = 50;
  *f = 60;

#ifdef AR_DEBUG_LOG
  printf("stack alloc: %d, %d, %d\n", *d, *e, *f);
#endif

  PASS();
}

static void test_arena_dyn_init() {
  TEST("test_arena_dyn_init");

  Arena *dyn = arena_dynit(MB(1));
  assert(dyn->capacity == 1000000);
  assert(dyn->offset == 0);

  ar_destroy(dyn);

  PASS();
}

static void test_arena_dyn_alloc() {
  TEST("test_arena_dyn_alloc");

  Arena *dyn = arena_dynit(MB(1));
  assert(dyn->capacity == 1000000);
  assert(dyn->offset == 0);

  int *a = arena_alloc(dyn, 1, int);
  assert(dyn->offset == 4);
  int *b = arena_alloc(dyn, 1, int);
  assert(dyn->offset == 8);
  int *c = arena_alloc(dyn, 1, int);
  assert(dyn->offset == 12);

  *a = 10;
  *b = 20;
  *c = 30;

  ar_destroy(dyn);

#ifdef AR_DEBUG_LOG
  printf("dyb alloc: %d, %d, %d\n", *a, *b, *c);
#endif

  PASS();
}
static void test_struct_alloc() {
  TEST("test_struct_alloc");

  Arena stack;
  arena_init(stack, MB(10));

  int *i1 = arena_alloc(&stack, 1, int);
  assert(stack.offset == sizeof(int));
#ifdef AR_DEBUG_LOG
  printf("\noffset: %zu\n", stack.offset);
#endif

  Person *p1 = arena_alloc(&stack, 1, Person);
  assert(stack.offset >= sizeof(int) + sizeof(Person));
#ifdef AR_DEBUG_LOG
  printf("offset: %zu\n", stack.offset);
#endif

  Person *p2 = arena_alloc(&stack, 1, Person);
  assert(stack.offset >= sizeof(int) + 2 * sizeof(Person));
#ifdef AR_DEBUG_LOG
  printf("offset: %zu\n", stack.offset);
#endif

  const char *string = arena_alloc(&stack, 201, char);
  assert(stack.offset >= sizeof(int) + 2 * sizeof(Person) + 201);
#ifdef AR_DEBUG_LOG
  printf("offset: %zu\n", stack.offset);
#endif

  Person *p3 = arena_alloc(&stack, 1, Person);
  assert(stack.offset >= sizeof(int) + 3 * sizeof(Person) + 200);
#ifdef AR_DEBUG_LOG
  printf("offset: %zu\n", stack.offset);
#endif

  *i1 = 100;

  *p1 = make_person("mario", "mario");
  *p2 = make_person("luigi", "mario");
  *p3 = make_person("bowser", "bowser");

  string = "";
  printf("%s", string);
#ifdef AR_DEBUG_LOG
  puts("");
  print_person(*p1);
  print_person(*p2);
  print_person(*p3);
#endif

  PASS();
}

static void test_various_allocs() {
  TEST("test_various_allocs");

  Arena stack;
  arena_init(stack, KB(1));

  int *i1 = arena_alloc(&stack, 1, int);
  *i1 = 100;
#ifdef AR_DEBUG_LOG
  puts("\n1) int allocated");
  ar_print(stack);
#endif

  Person *p1 = arena_alloc(&stack, 1, Person);
  *p1 = make_person("mario", "mario");
#ifdef AR_DEBUG_LOG
  puts("2) Person allocated");
  ar_print(stack);
#endif

  const char *string = arena_alloc(&stack, 201, char);
  string = "";
  printf("%s", string);
#ifdef AR_DEBUG_LOG
  puts("3) cstring allocated");
  ar_print(stack);
#endif

  float *f1 = arena_alloc(&stack, 1, float);
  *f1 = 9.0f;
#ifdef AR_DEBUG_LOG
  puts("\n4) float allocated");
  ar_print(stack);
#endif

  double *arr = arena_alloc(&stack, 80, double);

  if (!arr) {
    puts("allocation failed");
    return;
  }
  for (int i = 0; i < 80; i++)
    arr[i] = (double)i;

#ifdef AR_DEBUG_LOG
  puts("\n5) double array allocated");
  ar_print(stack);
#endif

  uptr *ptr = arena_alloc(&stack, 1, uptr);
  *ptr = 1000L;

#ifdef AR_DEBUG_LOG
  puts("\n6) uintptr_t allocated");
  ar_print(stack);
#endif

  PASS();
}

int main() {
  puts("=== Running Arena Tests ===\n");

  test_arena_global_init();
  test_arena_global_alloc();
  test_arena_stack_init();
  test_arena_stack_alloc();
  test_arena_dyn_init();
  test_arena_dyn_alloc();
  test_struct_alloc();
  test_various_allocs();

  puts("\n=== All Tests Completed ===");

  return 0;
}

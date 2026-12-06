#ifndef FCUL_TEST_H
#define FCUL_TEST_H

#include <assert.h>

#define START_TEST(name)                                                       \
  printf("Running %s... ", name);                                              \
  fflush(stdout);
#define PASS() puts(" > PASSED")

#define FCUL_MAX_TEST_CASES 2048

#define test(case, ...)                                                        \
  static void test_##case (){                                                  \
      START_TEST("test_" #case);                                               \
      __VA_ARGS__                                                              \
      PASS();                                                                  \
}

#define tst_execute(...)\
int main() {\
  puts("=== Running Arena Tests ===\n"); \
  __VA_ARGS__ \
  puts("\n=== All Tests Completed ==="); \
  return 0;\
}

#endif // FCUL_TEST_H

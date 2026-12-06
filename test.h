#ifndef FCUL_TEST_H
#define FCUL_TEST_H

#include <assert.h>

#define START_TEST(name)                                                       \
  printf("Running %s... ", name);                                              \
  fflush(stdout);
#define PASS() puts(" > PASSED")

#define FCUL_MAX_TEST_CASES 2048

static void (*test_cases[FCUL_MAX_TEST_CASES])();
static int n_test_cases = 0;

#define test(case, ...)                                                        \
  static void test_##case (){                                                  \
      START_TEST("test_" #case);                                               \
      __VA_ARGS__                                                              \
      test_cases[n_test_cases++] = test_##case;                                \
      PASS();                                                                  \
}

#define tst_execute()                                                          \
  int main() {                                                                 \
    for (int i = 0; i < n_test_cases; i++) {                                   \
      test_cases[i]();                                                         \
    }                                                                          \
  }

#endif // FCUL_TEST_H

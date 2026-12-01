// standart library
#include <stdio.h>
#include <string.h>
// project's header
#include "../include/my_assert.h"

#define NULL_AS_STR "NULL"

AssertResult assert_eq_impl(CreateState actual, CreateState expected, int line,
                            int test_i, char *actual_str) {

  if (actual != expected) {
    fprintf(stderr,
            "[FAILURE] at line: %d text-index: %d, expected: %d, actual: %d "
            "from %s\n",
            line, test_i, expected, actual, actual_str);
    return ASSERT_FAILURE;
  }

  return actual == expected ? ASSERT_SUCCESS : ASSERT_UNKNOWN_ERROR;
}

AssertResult assert_eq_value(char *actual, char *expected, int line,
                             int test_i) {
  if (actual == NULL && actual == expected) {
    return ASSERT_SUCCESS;
  } else if (actual == NULL || expected == NULL) {
    fprintf(stderr,
            "[ERROR] at line: %d text-index: %d, expected: %s, actual: %s\n",
            line, test_i, expected, actual);
    return ASSERT_NULL_POINTER_ERROR;
  }
  if (strncmp(actual, expected, strlen(actual) + 1) != 0) {
    fprintf(stderr,
            "[FAILURE] at line: %d text-index: %d, expected: %s, actual: %s\n",
            line, test_i, expected, actual);
    return ASSERT_FAILURE;
  }
  return actual != NULL && strncmp(actual, expected, strlen(actual) + 1) == 0
             ? ASSERT_SUCCESS
             : ASSERT_UNKNOWN_ERROR;
}

void counting(AssertCounter *pcounter, AssertResult res) {
  if (pcounter == NULL) {
    return;
  }
  switch (res) {
  case ASSERT_NULL_POINTER_ERROR:
    ++pcounter->err_counter;
    break;
  case ASSERT_ERROR:
    ++pcounter->err_counter;
    break;
  case ASSERT_SUCCESS:
    ++pcounter->success_counter;
    break;
  case ASSERT_FAILURE:
    ++pcounter->fail_counter;
    break;
  case ASSERT_UNKNOWN_ERROR:
    ++pcounter->err_counter;
    break;
  default:
    break;
  }
}

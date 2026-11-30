// standart library
#include <stdbool.h>
#include <stdio.h>
// project's header
#include "../include/my_assert.h"

#define NULL_AS_STR "NULL"

AssertResult assert_eq_impl(bool expression, CreateState expected,
                            char *expression_str, int line) {

  if (expression_str == NULL) {
    return ASSERT_NULL_POINTER_ERROR;
  }

  if (!expression) {
    fprintf(stderr, "[FAILURE] at line: %d expected: %d, from %s\n", line,
            expected, expression_str);
    return ASSERT_FAILURE;
  }

  return expression ? ASSERT_SUCCESS : ASSERT_UNKNOWN_ERROR;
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

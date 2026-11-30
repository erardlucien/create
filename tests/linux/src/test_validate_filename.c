// standart library
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// project's header
#include "../include/my_assert.h"

struct AssertCreateState {
  char *value;
  CreateState expected;
};

typedef struct AssertCreateState AssertCreateState;

int main(void) {
  printf("TEST in %s\n", __FILE__);
  AssertCreateState tests[] = {
      {NULL, CREATE_NULL_POINTER_EXCEPTION}, {"?", CREATE_INVALID_FILENAME},
      {".c.c", CREATE_INVALID_FILENAME},     {"+.", CREATE_INVALID_FILENAME},
      {".m", CREATE_INVALID_FILENAME},       {"m.", CREATE_INVALID_FILENAME},
  };

  AssertCounter counter = {0, 0, 0};

  for (int i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
    if (tests[i].value == NULL) {
      ASSERT_EQ(validate_filename(tests[i].value, 1) == tests[i].expected,
                tests[i].expected, &counter);
    } else {
      ASSERT_EQ(validate_filename(tests[i].value, strlen(tests[i].value)) ==
                    tests[i].expected,
                tests[i].expected, &counter);
    }
  }

  printf("Success: %d, Error: %d, Failure: %d", counter.success_counter,
         counter.err_counter, counter.fail_counter);

  if (counter.err_counter > 0 || counter.fail_counter > 0) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

// standart library
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// project's library
#include "../../../common/include/files.h"
#include "../include/my_assert.h"

struct CreateStateAssert {
  char *value;
  CreateState expected;
};

typedef struct CreateStateAssert CreateStateAssert;

int main(void) {
  printf("---TEST---in file: %s\n", __FILE_NAME__);
  AssertCounter counter;

  CreateStateAssert asserts[] = {
      {"m.", CREATE_OK}, {"~", CREATE_INVALID_DIRPATH}, {"../", CREATE_OK},
      {"..", CREATE_OK}, {"?", CREATE_INVALID_DIRPATH},
  };

  for (size_t i = 0; i < sizeof(asserts) / sizeof(asserts[0]); ++i) {
    ASSERT_EQ(validate_dirpath(asserts[i].value, strlen(asserts[i].value)) ==
                  asserts[i].expected,
              asserts[i].expected, &counter);
  }
  printf("Success: %d, Error: %d, Failure %d\n", counter.success_counter,
         counter.err_counter, counter.fail_counter);
  if (counter.err_counter > 0 || counter.fail_counter > 0) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

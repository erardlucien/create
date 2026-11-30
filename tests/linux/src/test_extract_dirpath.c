// standart library
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// project's header
#include "../include/my_assert.h"

struct AssertCreateState {
  char **value;
  char *filepath;
  char *expected_dir;
  CreateState expected;
};

typedef struct AssertCreateState AssertCreateState;

int main(void) {

  AssertCounter counter = {0, 0, 0};

  AssertCreateState tests[] = {
      {NULL, "", NULL, CREATE_INVALID_FILEPATH},
      {(char **)malloc(sizeof(char *)), "", NULL, CREATE_INVALID_FILEPATH},
      {(char **)malloc(sizeof(char *)), "/home/dummy/Documents/main.txt",
       "/home/dummy/Documents/", CREATE_OK},
      {(char **)malloc(sizeof(char *)), "main.cpp", NULL,
       CREATE_INVALID_DIRPATH}};

  for (int i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
    char *actual = NULL;
    char **target = (tests[i].value == NULL) ? NULL : &actual;
    char *copy_filepath =
        (char *)malloc(sizeof(char) * (strlen(tests[i].filepath) + 1));
    snprintf(copy_filepath, (strlen(tests[i].filepath) + 1), "%s",
             tests[i].filepath);
    ASSERT_EQ(
        extract_directory_path(target, copy_filepath, strlen(copy_filepath)),
        tests[i].expected, &counter, i);
    ASSERT_EQ_VALUE(actual, tests[i].expected_dir, &counter, i);
    free(copy_filepath);
    if (tests[i].value != NULL) {
      free(tests[i].value);
    }
  }

  printf("Success: %d, Error: %d, Failure %d\n", counter.success_counter,
         counter.err_counter, counter.fail_counter);
  if (counter.err_counter > 0 || counter.fail_counter > 0) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

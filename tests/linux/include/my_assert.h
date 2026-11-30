#ifndef MY_ASSERT_H
#define MY_ASSERT_H
// standart library
#include <stdbool.h>
// project's header
#include "../../../common/include/files.h"

enum AssertResult {
  ASSERT_SUCCESS = 0,
  ASSERT_FAILURE = -1,
  ASSERT_UNKNOWN_ERROR = -2,
  ASSERT_ERROR = -3,
  ASSERT_NULL_POINTER_ERROR = -4,
};

typedef enum AssertResult AssertResult;

struct AssertCounter {
  int fail_counter;
  int err_counter;
  int success_counter;
};

typedef struct AssertCounter AssertCounter;

#define ASSERT_EQ(exp, expected, pcounter)                                     \
  counting(pcounter, assert_eq_impl((exp), (expected), (#exp), __LINE__))

extern AssertResult assert_eq_impl(bool expression, CreateState expected,
                                   char *expression_str, int line);

extern void counting(AssertCounter *pcounter, AssertResult res);

#endif // !MY_ASSERT_H

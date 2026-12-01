#ifndef MY_ASSERT_H
#define MY_ASSERT_H
// standart library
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

#define STR(x) #x
#define DSTR(x) STR(x)

#define ASSERT_EQ(actual, expected, pcounter, test_i)                          \
  counting(pcounter, assert_eq_impl((actual), (expected), __LINE__, test_i,    \
                                    DSTR(actual)))

extern AssertResult assert_eq_impl(CreateState actual, CreateState expected,
                                   int line, int test_i, char *actual_str);

extern void counting(AssertCounter *pcounter, AssertResult res);

#define ASSERT_EQ_VALUE(actual, expected, pcounter, test_i)                    \
  counting(pcounter, assert_eq_value((actual), (expected), __LINE__, test_i))

extern AssertResult assert_eq_value(char *actual, char *expected, int line,
                                    int test_i);

#endif // !MY_ASSERT_H

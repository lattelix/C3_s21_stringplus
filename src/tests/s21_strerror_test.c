#include <check.h>
#include <string.h>

#include "../s21_string.h"

#if defined(__APPLE__)
#define S21_ERR_MAX 106
#elif defined(__linux__)
#define S21_ERR_MAX 133
#else
#define S21_ERR_MAX 0
#endif

START_TEST(test_strerror_zero) {
  int err = 0;
  ck_assert_str_eq(s21_strerror(err), strerror(err));
}
END_TEST

#if defined(__APPLE__)
START_TEST(test_strerror_max) {
  int err = S21_ERR_MAX;
  ck_assert_str_eq(s21_strerror(err), strerror(err));
}
END_TEST
#endif

START_TEST(test_strerror_negative) {
  int err = -1;
  ck_assert_str_eq(s21_strerror(err), strerror(err));
}
END_TEST

START_TEST(test_strerror_over_max) {
  int err = S21_ERR_MAX + 1;
  ck_assert_str_eq(s21_strerror(err), strerror(err));
}
END_TEST

START_TEST(test_strerror_large) {
  int err = 200;
  ck_assert_str_eq(s21_strerror(err), strerror(err));
}
END_TEST

Suite* suite_s21_strerror(void) {
  Suite* suite = suite_create("s21_strerror");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strerror_zero);

#if defined(__APPLE__)
  tcase_add_test(tc_core, test_strerror_max);
#endif
  tcase_add_test(tc_core, test_strerror_negative);
  tcase_add_test(tc_core, test_strerror_over_max);
  tcase_add_test(tc_core, test_strerror_large);

  suite_add_tcase(suite, tc_core);

  return suite;
}

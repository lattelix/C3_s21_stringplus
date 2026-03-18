#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strncpy_n_less_than_src) {
  char dest[20] = "xxxxxxxxxxxxxxxxxxx";
  const char *src = "Hello, world!";
  s21_size n = 5;
  char expected[20];
  strcpy(expected, "xxxxxxxxxxxxxxxxxxx");
  strncpy(expected, src, n);
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, expected, sizeof(dest)), 0);
}
END_TEST

START_TEST(test_strncpy_n_equal_src) {
  char dest[20] = "xxxxxxxxxxxxxxxxxxx";
  const char *src = "Hello";
  s21_size n = 5;
  char expected[20];
  strcpy(expected, "xxxxxxxxxxxxxxxxxxx");
  strncpy(expected, src, n);
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, expected, sizeof(dest)), 0);
}
END_TEST

START_TEST(test_strncpy_n_greater_than_src) {
  char dest[20] = "xxxxxxxxxxxxxxxxxxx";
  const char *src = "Hello";
  s21_size n = 8;
  char expected[20];
  strcpy(expected, "xxxxxxxxxxxxxxxxxxx");
  strncpy(expected, src, n);
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, expected, sizeof(dest)), 0);
}
END_TEST

START_TEST(test_strncpy_zero_n) {
  char dest[20] = "xxxxxxxxxxxxxxxxxxx";
  const char *src = "Hello";
  s21_size n = 0;
  char expected[20];
  strcpy(expected, "xxxxxxxxxxxxxxxxxxx");
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, expected, sizeof(dest)), 0);
}
END_TEST

START_TEST(test_strncpy_empty_src) {
  char dest[20] = "xxxxxxxxxxxxxxxxxxx";
  const char *src = "";
  s21_size n = 5;
  char expected[20];
  strcpy(expected, "xxxxxxxxxxxxxxxxxxx");
  strncpy(expected, src, n);
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, expected, sizeof(dest)), 0);
}
END_TEST

START_TEST(test_strncpy_partial_does_not_affect_beyond_n) {
  char dest[10] = "abcdefghi";
  const char *src = "12345";
  s21_size n = 3;
  const char expected[10] = "123defghi";
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, expected, sizeof(dest)), 0);
}
END_TEST

START_TEST(test_strncpy_large) {
  char dest[100] = {0};
  const char *src = "This is a long source string for testing strncpy.";
  s21_size n = 50;
  char expected[100] = {0};
  strncpy(expected, src, n);
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, expected, 100), 0);
}
END_TEST

START_TEST(test_strncpy_embedded_null) {
  const char src[] = "abc\0def";
  char dest[10] = "xxxxxxxxx";
  s21_size n = 7;
  char std_dest[10] = "xxxxxxxxx";
  strncpy(std_dest, src, n);
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, std_dest, 10), 0);
}
END_TEST

START_TEST(test_strncpy_embedded_null_short_src) {
  const char src[] = "ab\0c";
  char dest[10] = "xxxxxxxxx";
  s21_size n = 5;
  char std_dest[10] = "xxxxxxxxx";
  strncpy(std_dest, src, n);
  char *result = s21_strncpy(dest, src, n);
  ck_assert_ptr_eq(result, dest);
  ck_assert_int_eq(memcmp(dest, std_dest, 10), 0);
}
END_TEST

Suite *suite_s21_strncpy(void) {
  Suite *suite = suite_create("s21_strncpy");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strncpy_n_less_than_src);
  tcase_add_test(tc_core, test_strncpy_n_equal_src);
  tcase_add_test(tc_core, test_strncpy_n_greater_than_src);
  tcase_add_test(tc_core, test_strncpy_zero_n);
  tcase_add_test(tc_core, test_strncpy_empty_src);
  tcase_add_test(tc_core, test_strncpy_partial_does_not_affect_beyond_n);
  tcase_add_test(tc_core, test_strncpy_large);
  tcase_add_test(tc_core, test_strncpy_embedded_null);
  tcase_add_test(tc_core, test_strncpy_embedded_null_short_src);

  suite_add_tcase(suite, tc_core);

  return suite;
}

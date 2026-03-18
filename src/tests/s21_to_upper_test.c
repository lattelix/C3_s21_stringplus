#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_to_upper_basic) {
  const char* src = "Hello, World! 123";
  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "HELLO, WORLD! 123");
  free(result);
}

START_TEST(test_to_upper_already_upper) {
  const char* src = "HELLO";
  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "HELLO");
  free(result);
}

START_TEST(test_to_upper_all_lower) {
  const char* src = "abcdefghijklmnopqrstuvwxyz";
  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
  free(result);
}

START_TEST(test_to_upper_no_letters) {
  const char* src = "123!@#";
  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "123!@#");
  free(result);
}

START_TEST(test_to_upper_empty) {
  const char* src = "";
  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "");
  free(result);
}

START_TEST(test_to_upper_null) {
  char* result = s21_to_upper(NULL);
  ck_assert_ptr_null(result);
}

START_TEST(test_to_upper_original_unchanged) {
  char src[] = "Hello";
  char copy[] = "Hello";
  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(src, copy);
  ck_assert_str_eq(result, "HELLO");
  free(result);
}

START_TEST(test_to_upper_different_ptr) {
  const char* src = "Hello";
  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_ptr_ne(result, src);
  free(result);
}

START_TEST(test_to_upper_long) {
  char* src = malloc(1001);
  char* expected = malloc(1001);
  ck_assert_ptr_nonnull(src);
  ck_assert_ptr_nonnull(expected);
  for (int i = 0; i < 1000; i++) {
    src[i] = 'a' + (i % 26);
    expected[i] = 'A' + (i % 26);
  }
  src[1000] = '\0';
  expected[1000] = '\0';

  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, expected);

  free(src);
  free(expected);
  free(result);
}

START_TEST(test_to_upper_boundaries) {
  const char* src = "`abcdefghijklmnopqrstuvwxyz{";
  const char* expected = "`ABCDEFGHIJKLMNOPQRSTUVWXYZ{";
  char* result = s21_to_upper(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, expected);
  free(result);
}

Suite* suite_s21_to_upper(void) {
  Suite* suite = suite_create("s21_to_upper");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_to_upper_basic);
  tcase_add_test(tc_core, test_to_upper_already_upper);
  tcase_add_test(tc_core, test_to_upper_all_lower);
  tcase_add_test(tc_core, test_to_upper_no_letters);
  tcase_add_test(tc_core, test_to_upper_empty);
  tcase_add_test(tc_core, test_to_upper_null);
  tcase_add_test(tc_core, test_to_upper_original_unchanged);
  tcase_add_test(tc_core, test_to_upper_different_ptr);
  tcase_add_test(tc_core, test_to_upper_long);
  tcase_add_test(tc_core, test_to_upper_boundaries);

  suite_add_tcase(suite, tc_core);

  return suite;
}

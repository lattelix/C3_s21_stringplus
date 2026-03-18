#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_to_lower_basic) {
  const char* src = "Hello, World! 123";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "hello, world! 123");
  free(result);
}
END_TEST

START_TEST(test_to_lower_already_lower) {
  const char* src = "hello";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "hello");
  free(result);
}
END_TEST

START_TEST(test_to_lower_all_upper) {
  const char* src = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "abcdefghijklmnopqrstuvwxyz");
  free(result);
}
END_TEST

START_TEST(test_to_lower_no_letters) {
  const char* src = "123!@#";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "123!@#");
  free(result);
}
END_TEST

START_TEST(test_to_lower_empty) {
  const char* src = "";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_to_lower_null) {
  char* result = s21_to_lower(NULL);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_to_lower_original_unchanged) {
  char src[] = "Hello";
  char copy[] = "Hello";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(src, copy);
  ck_assert_str_eq(result, "hello");
  free(result);
}
END_TEST

START_TEST(test_to_lower_different_ptr) {
  const char* src = "Hello";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_ptr_ne(result, src);
  free(result);
}
END_TEST

START_TEST(test_to_lower_long) {
  char* src = malloc(1001);
  char* expected = malloc(1001);
  ck_assert_ptr_nonnull(src);
  ck_assert_ptr_nonnull(expected);
  for (int i = 0; i < 1000; i++) {
    src[i] = 'A' + (i % 26);
    expected[i] = 'a' + (i % 26);
  }
  src[1000] = '\0';
  expected[1000] = '\0';

  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, expected);

  free(src);
  free(expected);
  free(result);
}
END_TEST

START_TEST(test_to_lower_boundaries) {
  const char* src = "@ABCDEFGHIJKLMNOPQRSTUVWXYZ[";
  const char* expected = "@abcdefghijklmnopqrstuvwxyz[";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

START_TEST(test_to_lower_mixed_ascii) {
  const char* src = "A1b2C3!?";
  const char* expected = "a1b2c3!?";
  char* result = s21_to_lower(src);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, expected);
  free(result);
}
END_TEST

Suite* suite_s21_to_lower(void) {
  Suite* suite = suite_create("s21_to_lower");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_to_lower_basic);
  tcase_add_test(tc_core, test_to_lower_already_lower);
  tcase_add_test(tc_core, test_to_lower_all_upper);
  tcase_add_test(tc_core, test_to_lower_no_letters);
  tcase_add_test(tc_core, test_to_lower_empty);
  tcase_add_test(tc_core, test_to_lower_null);
  tcase_add_test(tc_core, test_to_lower_original_unchanged);
  tcase_add_test(tc_core, test_to_lower_different_ptr);
  tcase_add_test(tc_core, test_to_lower_long);
  tcase_add_test(tc_core, test_to_lower_boundaries);
  tcase_add_test(tc_core, test_to_lower_mixed_ascii);

  suite_add_tcase(suite, tc_core);

  return suite;
}

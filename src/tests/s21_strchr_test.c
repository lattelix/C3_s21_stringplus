#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strchr_found_first) {
  char str[] = "Hello";
  int c = 'H';
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_found_middle) {
  char str[] = "Hello";
  int c = 'l';
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_found_last) {
  char str[] = "Hello";
  int c = 'o';
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_found_null) {
  char str[] = "Hello";
  int c = '\0';
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_not_found) {
  char str[] = "Hello";
  int c = 'x';
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_empty_null) {
  char str[] = "";
  int c = '\0';
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_empty_char) {
  char str[] = "";
  int c = 'a';
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_repeat) {
  char str[] = "abacad";
  int c = 'a';
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_high_ascii) {
  unsigned char str_bytes[] = {200, 'b', 'c', 0};
  char *str = (char *)str_bytes;
  int c = 200;
  void *expected = strchr(str, c);
  void *result = s21_strchr(str, c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strchr_negative_c) {
  unsigned char str_bytes[] = {206, 0};
  char *str = (char *)str_bytes;
  int c = -50;
  void *expected = strchr(str, (unsigned char)c);
  void *result = s21_strchr(str, (unsigned char)c);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

Suite *suite_s21_strchr(void) {
  Suite *suite = suite_create("s21_strchr");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strchr_found_first);
  tcase_add_test(tc_core, test_strchr_found_middle);
  tcase_add_test(tc_core, test_strchr_found_last);
  tcase_add_test(tc_core, test_strchr_found_null);
  tcase_add_test(tc_core, test_strchr_not_found);
  tcase_add_test(tc_core, test_strchr_empty_null);
  tcase_add_test(tc_core, test_strchr_empty_char);
  tcase_add_test(tc_core, test_strchr_repeat);
  tcase_add_test(tc_core, test_strchr_high_ascii);
  tcase_add_test(tc_core, test_strchr_negative_c);

  suite_add_tcase(suite, tc_core);

  return suite;
}

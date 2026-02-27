#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strcspn_normal) {
  const char *str1 = "hello world";
  const char *str2 = " ";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_no_match) {
  const char *str1 = "abcdef";
  const char *str2 = "xyz";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_first_match) {
  const char *str1 = "hello";
  const char *str2 = "h";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_empty_str1) {
  const char *str1 = "";
  const char *str2 = "abc";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_empty_str2) {
  const char *str1 = "hello";
  const char *str2 = "";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_both_empty) {
  const char *str1 = "";
  const char *str2 = "";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_multiple_chars) {
  const char *str1 = "abcdef";
  const char *str2 = "xce";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_first_match_multiple) {
  const char *str1 = "hello";
  const char *str2 = "ey";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_high_ascii) {
  unsigned char str1_bytes[] = {200, 201, 202, 0};
  unsigned char str2_bytes[] = {201, 0};
  const char *str1 = (const char *)str1_bytes;
  const char *str2 = (const char *)str2_bytes;
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_match_at_end) {
  const char *str1 = "abcdef";
  const char *str2 = "f";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_duplicate_in_str2) {
  const char *str1 = "abcde";
  const char *str2 = "cc";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strcspn_long) {
  char str1[1000];
  memset(str1, 'a', 999);
  str1[999] = '\0';
  const char *str2 = "b";
  s21_size expected = strcspn(str1, str2);
  s21_size result = s21_strcspn(str1, str2);
  ck_assert_int_eq(result, expected);
}
END_TEST

Suite *suite_s21_strcspn(void) {
  Suite *suite = suite_create("s21_strcspn");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strcspn_normal);
  tcase_add_test(tc_core, test_strcspn_no_match);
  tcase_add_test(tc_core, test_strcspn_first_match);
  tcase_add_test(tc_core, test_strcspn_empty_str1);
  tcase_add_test(tc_core, test_strcspn_empty_str2);
  tcase_add_test(tc_core, test_strcspn_both_empty);
  tcase_add_test(tc_core, test_strcspn_multiple_chars);
  tcase_add_test(tc_core, test_strcspn_first_match_multiple);
  tcase_add_test(tc_core, test_strcspn_high_ascii);
  tcase_add_test(tc_core, test_strcspn_match_at_end);
  tcase_add_test(tc_core, test_strcspn_duplicate_in_str2);
  tcase_add_test(tc_core, test_strcspn_long);

  suite_add_tcase(suite, tc_core);

  return suite;
}
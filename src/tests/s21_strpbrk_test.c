#include <check.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strpbrk_found_first) {
  const char str[] = "abcde";
  const char accept[] = "a";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_found_middle) {
  const char str[] = "abcde";
  const char accept[] = "xby";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_found_last) {
  const char str[] = "abcde";
  const char accept[] = "zde";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_not_found) {
  const char str[] = "abcde";
  const char accept[] = "xyz";
  const void* expected = strpbrk(str, accept);
  const void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_empty_accept) {
  const char str[] = "abcde";
  const char accept[] = "";
  const void* expected = strpbrk(str, accept);
  const void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_empty_str1) {
  const char str[] = "";
  const char accept[] = "abc";
  const void* expected = strpbrk(str, accept);
  const void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_repeated) {
  const char str[] = "abacad";
  const char accept[] = "dca";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

Suite* suite_s21_strpbrk(void) {
  Suite* suite = suite_create("s21_strpbrk");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strpbrk_found_first);
  tcase_add_test(tc_core, test_strpbrk_found_middle);
  tcase_add_test(tc_core, test_strpbrk_found_last);
  tcase_add_test(tc_core, test_strpbrk_not_found);
  tcase_add_test(tc_core, test_strpbrk_empty_accept);
  tcase_add_test(tc_core, test_strpbrk_empty_str1);
  tcase_add_test(tc_core, test_strpbrk_repeated);

  suite_add_tcase(suite, tc_core);

  return suite;
}

#include <check.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strpbrk_found_first) {
  char str[] = "abcde";
  char accept[] = "a";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_found_middle) {
  char str[] = "abcde";
  char accept[] = "xby";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_found_last) {
  char str[] = "abcde";
  char accept[] = "zde";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_not_found) {
  char str[] = "abcde";
  char accept[] = "xyz";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_empty_accept) {
  char str[] = "abcde";
  char accept[] = "";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_empty_str1) {
  char str[] = "";
  char accept[] = "abc";
  void* expected = strpbrk(str, accept);
  void* result = s21_strpbrk(str, accept);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_strpbrk_repeated) {
  char str[] = "abacad";
  char accept[] = "dca";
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

#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strncmp_equal_short_n) {
  char str1[] = "Hello";
  char str2[] = "Hello";
  int n = 3;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_equal_exact) {
  char str1[] = "Hello";
  char str2[] = "Hello";
  int n = 5;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_diff_first_less) {
  char str1[] = "Axxx";
  char str2[] = "Bxxx";
  int n = 4;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_diff_first_greater) {
  char str1[] = "Bxxx";
  char str2[] = "Axxx";
  int n = 4;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_diff_middle) {
  char str1[] = "abXd";
  char str2[] = "abYd";
  int n = 4;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_diff_end) {
  char str1[] = "abcX";
  char str2[] = "abcY";
  int n = 4;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_prefix) {
  char str1[] = "abc";
  char str2[] = "abcdef";
  int n = 3;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_zero_len) {
  char str1[] = "abc";
  char str2[] = "def";
  int n = 0;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_empty_vs_nonempty) {
  char str1[] = "";
  char str2[] = "abc";
  int n = 3;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

// START_TEST(test_strncmp_both_empty) { // TODO remove this?
//   char str1[] = "";
//   char str2[] = "";
//   int n = 5;
//   int expected = strncmp(str1, str2, n);
//   int result = s21_strncmp(str1, str2, n);
//   ck_assert_int_eq(result, expected);
// }
// END_TEST

// START_TEST(test_strncmp_n_bigger) { // TODO remove this?
//   char str1[] = "abc";
//   char str2[] = "abc";
//   int n = 10;
//   int expected = strncmp(str1, str2, n);
//   int result = s21_strncmp(str1, str2, n);
//   ck_assert_int_eq(result, expected);
// }
// END_TEST

START_TEST(test_strncmp_until_null) {
  char str1[] = "abc\0def";
  char str2[] = "abc\0ghi";
  int n = 7;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_unsigned_char) {
  unsigned char s1[] = {0xFE, 'b', 0};
  unsigned char s2[] = {0xFF, 'b', 0};
  int n = 2;
  int expected = strncmp((char *)s1, (char *)s2, n);
  int result = s21_strncmp((char *)s1, (char *)s2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_negative) {
  char s1[] = {-50, 0};
  char s2[] = {-40, 0};
  int n = 1;
  int expected = strncmp(s1, s2, n);
  int result = s21_strncmp(s1, s2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_one_byte_equal) {
  char str1[] = "a";
  char str2[] = "a";
  int n = 1;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_one_byte_diff) {
  char str1[] = "a";
  char str2[] = "b";
  int n = 1;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_digits) {
  char str1[] = "123";
  char str2[] = "124";
  int n = 3;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_prefix_longer_n) {
  char str1[] = "abc";
  char str2[] = "ab";
  int n = 3;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(test_strncmp_shorter_prefix) {
  char str1[] = "ab";
  char str2[] = "abc";
  int n = 3;
  int expected = strncmp(str1, str2, n);
  int result = s21_strncmp(str1, str2, n);
  ck_assert_int_eq(result, expected);
}
END_TEST

Suite *suite_s21_strncmp(void) {
  Suite *suite = suite_create("s21_strncmp");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strncmp_equal_short_n);
  tcase_add_test(tc_core, test_strncmp_equal_exact);
  tcase_add_test(tc_core, test_strncmp_diff_first_less);
  tcase_add_test(tc_core, test_strncmp_diff_first_greater);
  tcase_add_test(tc_core, test_strncmp_diff_middle);
  tcase_add_test(tc_core, test_strncmp_diff_end);
  tcase_add_test(tc_core, test_strncmp_prefix);
  tcase_add_test(tc_core, test_strncmp_zero_len);
  tcase_add_test(tc_core, test_strncmp_empty_vs_nonempty);
  //   tcase_add_test(tc_core, test_strncmp_both_empty); //TODO remove?
  tcase_add_test(tc_core, test_strncmp_until_null);
  tcase_add_test(tc_core, test_strncmp_unsigned_char);
  tcase_add_test(tc_core, test_strncmp_negative);
  //   tcase_add_test(tc_core, test_strncmp_n_bigger); //TODO remove?
  tcase_add_test(tc_core, test_strncmp_one_byte_equal);
  tcase_add_test(tc_core, test_strncmp_one_byte_diff);
  tcase_add_test(tc_core, test_strncmp_digits);
  tcase_add_test(tc_core, test_strncmp_prefix_longer_n);
  tcase_add_test(tc_core, test_strncmp_shorter_prefix);
  suite_add_tcase(suite, tc_core);

  return suite;
}
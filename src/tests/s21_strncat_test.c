#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strncat_normal) {
  char dest[20] = "Hello ";
  const char src[] = "world!";
  char* result = s21_strncat(dest, src, 3);
  ck_assert_ptr_eq(result, dest);
  ck_assert_str_eq(dest, "Hello wor");
}
END_TEST

START_TEST(test_strncat_full) {
  char dest[20] = "Hello ";
  const char src[] = "world!";
  char* result = s21_strncat(dest, src, 10);
  ck_assert_ptr_eq(result, dest);
  ck_assert_str_eq(dest, "Hello world!");
}
END_TEST

START_TEST(test_strncat_zero_n) {
  char dest[20] = "Hello";
  const char src[] = " world!";
  char* result = s21_strncat(dest, src, 0);
  ck_assert_ptr_eq(result, dest);
  ck_assert_str_eq(dest, "Hello");
}
END_TEST

START_TEST(test_strncat_empty_dest) {
  char dest[20] = "";
  const char src[] = "Hello";
  char* result = s21_strncat(dest, src, 5);
  ck_assert_ptr_eq(result, dest);
  ck_assert_str_eq(dest, "Hello");
}
END_TEST

START_TEST(test_strncat_empty_src) {
  char dest[20] = "Hello";
  const char src[] = "";
  char* result = s21_strncat(dest, src, 10);
  ck_assert_ptr_eq(result, dest);
  ck_assert_str_eq(dest, "Hello");
}
END_TEST

START_TEST(test_strncat_partial) {
  char dest[20] = "abc";
  const char src[] = "defghijk";
  char* result = s21_strncat(dest, src, 3);
  ck_assert_ptr_eq(result, dest);
  ck_assert_str_eq(dest, "abcdef");
}
END_TEST

START_TEST(test_strncat_n_large) {
  char dest[30] = "start";
  const char src[] = "end";
  char* result = s21_strncat(dest, src, 100);
  ck_assert_ptr_eq(result, dest);
  ck_assert_str_eq(dest, "startend");
}
END_TEST

START_TEST(test_strncat_ensure_null) {
  char dest[10] = "abc";
  const char src[] = "def";
  s21_strncat(dest, src, 2);
  ck_assert_str_eq(dest, "abcde");
  ck_assert_int_eq(dest[5], '\0');
}
END_TEST

START_TEST(test_strncat_n_minus_one) {
  char dest[20] = "prefix_";
  const char src[] = "suffix";
  s21_strncat(dest, src, 3);
  ck_assert_str_eq(dest, "prefix_suf");
}
END_TEST

START_TEST(test_strncat_exact_fit) {
  char dest[7] = "abc";
  const char src[] = "def";
  s21_strncat(dest, src, 3);
  ck_assert_str_eq(dest, "abcdef");
}
END_TEST

START_TEST(test_strncat_zero_n_empty_dest) {
  char dest[10] = "";
  const char src[] = "xyz";
  s21_strncat(dest, src, 0);
  ck_assert_str_eq(dest, "");
}
END_TEST

START_TEST(test_strncat_src_len_eq_n) {
  char dest[20] = "Hello ";
  const char src[] = "world";
  s21_strncat(dest, src, 5);
  ck_assert_str_eq(dest, "Hello world");
}
END_TEST

START_TEST(test_strncat_dst_ptr_not_changed) {
  char dest[20] = "Hello ";
  const char src[] = "world";
  char* ptr = s21_strncat(dest, src, 5);
  ck_assert_ptr_eq(dest, ptr);
}
END_TEST

Suite* suite_s21_strncat(void) {
  Suite* suite = suite_create("s21_strncat");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strncat_normal);
  tcase_add_test(tc_core, test_strncat_full);
  tcase_add_test(tc_core, test_strncat_zero_n);
  tcase_add_test(tc_core, test_strncat_empty_dest);
  tcase_add_test(tc_core, test_strncat_empty_src);
  tcase_add_test(tc_core, test_strncat_partial);
  tcase_add_test(tc_core, test_strncat_n_large);
  tcase_add_test(tc_core, test_strncat_ensure_null);
  tcase_add_test(tc_core, test_strncat_n_minus_one);
  tcase_add_test(tc_core, test_strncat_exact_fit);
  tcase_add_test(tc_core, test_strncat_zero_n_empty_dest);
  tcase_add_test(tc_core, test_strncat_src_len_eq_n);
  tcase_add_test(tc_core, test_strncat_dst_ptr_not_changed);

  suite_add_tcase(suite, tc_core);

  return suite;
}

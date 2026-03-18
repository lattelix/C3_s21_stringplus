#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_insert_beginning) {
  const char* src = "world!";
  const char* str = "Hello, ";
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello, world!");
  ck_assert_ptr_ne(result, src);
  ck_assert_ptr_ne(result, str);
  free(result);
}
END_TEST

START_TEST(test_insert_middle) {
  const char* src = "Hello world!";
  const char* str = "beautiful ";
  size_t start_index = 6;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello beautiful world!");
  free(result);
}
END_TEST

START_TEST(test_insert_end) {
  const char* src = "Hello";
  const char* str = " world!";
  size_t start_index = 5;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello world!");
  free(result);
}
END_TEST

START_TEST(test_insert_empty_str) {
  const char* src = "Hello";
  const char* str = "";
  size_t start_index = 2;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello");
  ck_assert_ptr_ne(result, src);
  free(result);
}
END_TEST

START_TEST(test_insert_empty_src) {
  const char* src = "";
  const char* str = "Hello";
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_insert_both_empty) {
  const char* src = "";
  const char* str = "";
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_insert_index_out_of_range) {
  const char* src = "Hello";
  const char* str = "world";
  size_t start_index = 10;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_insert_src_null) {
  const char* src = NULL;
  const char* str = "world";
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_insert_str_null) {
  const char* src = "Hello";
  const char* str = NULL;
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_insert_both_null) {
  const char* src = NULL;
  const char* str = NULL;
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_insert_long) {
  char* src = malloc(1000);
  char* str = malloc(1000);
  ck_assert_ptr_nonnull(src);
  ck_assert_ptr_nonnull(str);
  for (int i = 0; i < 999; i++) {
    src[i] = 'a';
    str[i] = 'b';
  }
  src[999] = '\0';
  str[999] = '\0';
  size_t start_index = 500;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);

  ck_assert_int_eq(strlen(result), strlen(src) + strlen(str));

  ck_assert_int_eq(result[0], 'a');
  ck_assert_int_eq(result[499], 'a');
  ck_assert_int_eq(result[500], 'b');
  ck_assert_int_eq(result[500 + 999 - 1], 'b');
  ck_assert_int_eq(result[500 + 999], 'a');
  ck_assert_int_eq(result[500 + 999 + 499 - 1],
                   'a');  // TODO убедить себя что надо именно так
  ck_assert_int_eq(result[500 + 999 + 499], '\0');
  free(src);
  free(str);
  free(result);
}
END_TEST

START_TEST(test_insert_original_unchanged) {
  char src[] = "Hello";
  char str[] = "world";
  char src_copy[] = "Hello";
  char str_copy[] = "world";
  size_t start_index = 2;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(src, src_copy);
  ck_assert_str_eq(str, str_copy);
  free(result);
}
END_TEST

START_TEST(test_insert_empty_src_beginning) {
  const char* src = "";
  const char* str = "abc";
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "abc");
  free(result);
}
END_TEST

START_TEST(test_insert_beginning_empty_str) {
  const char* src = "abc";
  const char* str = "";
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "abc");
  free(result);
}
END_TEST

START_TEST(test_insert_empty_src_end) {
  const char* src = "";
  const char* str = "abc";
  size_t start_index = 0;
  char* result = s21_insert(src, str, start_index);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "abc");
  free(result);
}
END_TEST

Suite* suite_s21_insert(void) {
  Suite* suite = suite_create("s21_insert");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_insert_beginning);
  tcase_add_test(tc_core, test_insert_middle);
  tcase_add_test(tc_core, test_insert_end);
  tcase_add_test(tc_core, test_insert_empty_str);
  tcase_add_test(tc_core, test_insert_empty_src);
  tcase_add_test(tc_core, test_insert_both_empty);
  tcase_add_test(tc_core, test_insert_index_out_of_range);
  tcase_add_test(tc_core, test_insert_src_null);
  tcase_add_test(tc_core, test_insert_str_null);
  tcase_add_test(tc_core, test_insert_both_null);
  tcase_add_test(tc_core, test_insert_long);
  tcase_add_test(tc_core, test_insert_original_unchanged);
  tcase_add_test(tc_core, test_insert_empty_src_beginning);
  tcase_add_test(tc_core, test_insert_beginning_empty_str);
  tcase_add_test(tc_core, test_insert_empty_src_end);

  suite_add_tcase(suite, tc_core);

  return suite;
}

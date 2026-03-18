#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_trim_spaces) {
  const char *src = "   Hello, world!   ";
  const char *trim_chars = " ";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello, world!");
  free(result);
}
END_TEST

START_TEST(test_trim_tabs_spaces) {
  const char *src = "\t\t Hello, world! \t";
  const char *trim_chars = " \t";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello, world!");
  free(result);
}
END_TEST

START_TEST(test_trim_tabs_not_spaces) {
  const char *src = "\t\t Hello, world! \t";
  const char *trim_chars = "\t";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, " Hello, world! ");
  free(result);
}
END_TEST

START_TEST(test_trim_punctuation) {
  const char *src = "!!!Hello, world!!!???";
  const char *trim_chars = "!?";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello, world");
  free(result);
}
END_TEST

START_TEST(test_trim_left_only) {
  const char *src = "***text";
  const char *trim_chars = "*";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "text");
  free(result);
}
END_TEST

START_TEST(test_trim_right_only) {
  const char *src = "text***";
  const char *trim_chars = "*";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "text");
  free(result);
}
END_TEST

START_TEST(test_trim_both_sides) {
  const char *src = "***Hello, world!???";
  const char *trim_chars = "*?";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello, world!");
  free(result);
}
END_TEST

START_TEST(test_trim_empty_trim_chars) {
  const char *src = "   Hello, world!   ";
  const char *trim_chars = "";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "   Hello, world!   ");
  ck_assert_ptr_ne(result, src);
  free(result);
}
END_TEST

START_TEST(test_trim_empty_src) {
  const char *src = "";
  const char *trim_chars = " ";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_trim_both_empty) {
  const char *src = "";
  const char *trim_chars = "";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_trim_all_chars) {
  const char *src = "*****";
  const char *trim_chars = "*";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "");
  free(result);
}
END_TEST

START_TEST(test_trim_mixed) {
  const char *src = "***abc***def***";
  const char *trim_chars = "*";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "abc***def");
  free(result);
}
END_TEST

START_TEST(test_trim_no_match) {
  const char *src = "Hello";
  const char *trim_chars = "x";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, "Hello");
  free(result);
}
END_TEST

START_TEST(test_trim_src_null) {
  const char *src = NULL;
  const char *trim_chars = " ";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_trim_trim_chars_null) {
  const char *src = "Hello";
  const char *trim_chars = NULL;
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_trim_both_null) {
  const char *src = NULL;
  const char *trim_chars = NULL;
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_trim_long) {
  char *src = malloc(1001);
  char *expected = malloc(1001);
  ck_assert_ptr_nonnull(src);
  ck_assert_ptr_nonnull(expected);
  for (int i = 0; i < 1000; i++) {
    if (i < 100)
      src[i] = ' ';
    else if (i >= 900)
      src[i] = ' ';
    else
      src[i] = 'a' + (i % 26);
  }
  src[1000] = '\0';
  for (int i = 0; i < 800; i++) {
    expected[i] = 'a' + ((i + 100) % 26);
  }
  expected[800] = '\0';
  const char *trim_chars = " ";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(result, expected);
  free(src);
  free(expected);
  free(result);
}
END_TEST

START_TEST(test_trim_original_unchanged) {
  char src[] = "  Hello  ";
  char src_copy[] = "  Hello  ";
  const char *trim_chars = " ";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_str_eq(src, src_copy);
  free(result);
}
END_TEST

START_TEST(test_trim_different_ptr) {
  const char *src = "  Hello  ";
  const char *trim_chars = " ";
  char *result = s21_trim(src, trim_chars);
  ck_assert_ptr_nonnull(result);
  ck_assert_ptr_ne(result, src);
  free(result);
}
END_TEST

Suite *suite_s21_trim(void) {
  Suite *suite = suite_create("s21_to_upper");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_trim_spaces);
  tcase_add_test(tc_core, test_trim_tabs_spaces);
  tcase_add_test(tc_core, test_trim_punctuation);
  tcase_add_test(tc_core, test_trim_left_only);
  tcase_add_test(tc_core, test_trim_right_only);
  tcase_add_test(tc_core, test_trim_both_sides);
  tcase_add_test(tc_core, test_trim_empty_trim_chars);
  tcase_add_test(tc_core, test_trim_empty_src);
  tcase_add_test(tc_core, test_trim_both_empty);
  tcase_add_test(tc_core, test_trim_all_chars);
  tcase_add_test(tc_core, test_trim_mixed);
  tcase_add_test(tc_core, test_trim_no_match);
  tcase_add_test(tc_core, test_trim_src_null);
  tcase_add_test(tc_core, test_trim_trim_chars_null);
  tcase_add_test(tc_core, test_trim_both_null);
  tcase_add_test(tc_core, test_trim_long);
  tcase_add_test(tc_core, test_trim_original_unchanged);
  tcase_add_test(tc_core, test_trim_different_ptr);
  tcase_add_test(tc_core, test_trim_tabs_not_spaces);

  suite_add_tcase(suite, tc_core);

  return suite;
}

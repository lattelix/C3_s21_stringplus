#include <check.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strtok_standard_split) {
  char actual[] = "alpha,beta,gamma";
  char expected[] = "alpha,beta,gamma";

  char* token_actual = s21_strtok(actual, ",");
  char* token_expected = strtok(expected, ",");
  ck_assert_str_eq(token_actual, token_expected);

  token_actual = s21_strtok(S21_NULL, ",");
  token_expected = strtok(S21_NULL, ",");
  ck_assert_str_eq(token_actual, token_expected);

  token_actual = s21_strtok(S21_NULL, ",");
  token_expected = strtok(S21_NULL, ",");
  ck_assert_str_eq(token_actual, token_expected);

  ck_assert_ptr_null(s21_strtok(S21_NULL, ","));
}
END_TEST

START_TEST(test_strtok_multiple_delimiters_in_row) {
  char actual[] = "one,,;two;;;three";
  char expected[] = "one,,;two;;;three";

  char* token_actual = s21_strtok(actual, ",;");
  char* token_expected = strtok(expected, ",;");
  ck_assert_str_eq(token_actual, token_expected);

  token_actual = s21_strtok(S21_NULL, ",;");
  token_expected = strtok(S21_NULL, ",;");
  ck_assert_str_eq(token_actual, token_expected);

  token_actual = s21_strtok(S21_NULL, ",;");
  token_expected = strtok(S21_NULL, ",;");
  ck_assert_str_eq(token_actual, token_expected);

  ck_assert_ptr_null(s21_strtok(S21_NULL, ",;"));
}
END_TEST

START_TEST(test_strtok_without_delimiters) {
  char actual[] = "single_token";
  char expected[] = "single_token";

  char* token_actual = s21_strtok(actual, ",;");
  char* token_expected = strtok(expected, ",;");
  ck_assert_str_eq(token_actual, token_expected);

  ck_assert_ptr_null(s21_strtok(S21_NULL, ",;"));
}
END_TEST

START_TEST(test_strtok_continue_with_null_first_arg) {
  char actual[] = "left|middle|right";
  char expected[] = "left|middle|right";

  char* token_actual = s21_strtok(actual, "|");
  char* token_expected = strtok(expected, "|");
  ck_assert_str_eq(token_actual, token_expected);

  token_actual = s21_strtok(S21_NULL, "|");
  token_expected = strtok(S21_NULL, "|");
  ck_assert_str_eq(token_actual, token_expected);

  token_actual = s21_strtok(S21_NULL, "|");
  token_expected = strtok(S21_NULL, "|");
  ck_assert_str_eq(token_actual, token_expected);
}
END_TEST

Suite* suite_s21_strtok(void) {
  Suite* suite = suite_create("s21_strtok");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strtok_standard_split);
  tcase_add_test(tc_core, test_strtok_multiple_delimiters_in_row);
  tcase_add_test(tc_core, test_strtok_without_delimiters);
  tcase_add_test(tc_core, test_strtok_continue_with_null_first_arg);

  suite_add_tcase(suite, tc_core);

  return suite;
}

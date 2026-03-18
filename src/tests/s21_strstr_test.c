#include <check.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_strstr_null_pointers) {
  ck_assert_ptr_null(s21_strstr(S21_NULL, "abc"));
  ck_assert_ptr_null(s21_strstr("abc", S21_NULL));
  ck_assert_ptr_null(s21_strstr(S21_NULL, S21_NULL));
}
END_TEST

START_TEST(test_strstr_match_at_beginning) {
  const char haystack[] = "prefix_body_suffix";
  const char needle[] = "prefix";

  ck_assert_ptr_eq(s21_strstr(haystack, needle), strstr(haystack, needle));
}
END_TEST

START_TEST(test_strstr_match_at_end) {
  const char haystack[] = "payload_tail";
  const char needle[] = "tail";

  ck_assert_ptr_eq(s21_strstr(haystack, needle), strstr(haystack, needle));
}
END_TEST

START_TEST(test_strstr_partial_match_then_full) {
  const char haystack[] = "abxabc";
  const char needle[] = "abc";

  ck_assert_ptr_eq(s21_strstr(haystack, needle), strstr(haystack, needle));
}
END_TEST

START_TEST(test_strstr_not_found) {
  const char haystack[] = "abcdef";
  const char needle[] = "xyz";

  ck_assert_ptr_eq(s21_strstr(haystack, needle), strstr(haystack, needle));
}
END_TEST

START_TEST(test_strstr_empty_needle) {
  const char haystack[] = "abcdef";

  ck_assert_ptr_eq(s21_strstr(haystack, ""), strstr(haystack, ""));
}
END_TEST

Suite* suite_s21_strstr(void) {
  Suite* suite = suite_create("s21_strstr");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_strstr_null_pointers);
  tcase_add_test(tc_core, test_strstr_match_at_beginning);
  tcase_add_test(tc_core, test_strstr_match_at_end);
  tcase_add_test(tc_core, test_strstr_partial_match_then_full);
  tcase_add_test(tc_core, test_strstr_not_found);
  tcase_add_test(tc_core, test_strstr_empty_needle);

  suite_add_tcase(suite, tc_core);

  return suite;
}

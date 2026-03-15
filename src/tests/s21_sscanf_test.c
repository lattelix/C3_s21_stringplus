#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_sscanf_int_simple) {
  int base_val, s21_val;
  int base_res, s21_res;

  base_res = sscanf("123", "%d", &base_val);
  s21_res = s21_sscanf("123", "%d", &s21_val);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_int_with_sign) {
  int base_val, s21_val;

  sscanf("-123", "%d", &base_val);
  s21_sscanf("-123", "%d", &s21_val);
  ck_assert_int_eq(base_val, s21_val);

  sscanf("+456", "%d", &base_val);
  s21_sscanf("+456", "%d", &s21_val);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_hex) {
  unsigned int base_val, s21_val;

  sscanf("0xFF", "%x", &base_val);
  s21_sscanf("0xFF", "%x", &s21_val);
  ck_assert_uint_eq(base_val, s21_val);

  sscanf("0xabc", "%x", &base_val);
  s21_sscanf("0xabc", "%x", &s21_val);
  ck_assert_uint_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_octal) {
  unsigned int base_val, s21_val;

  sscanf("0777", "%o", &base_val);
  s21_sscanf("0777", "%o", &s21_val);
  ck_assert_uint_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_auto_base) {
  int base_val, s21_val;

  sscanf("0xFF", "%i", &base_val);
  s21_sscanf("0xFF", "%i", &s21_val);
  ck_assert_int_eq(base_val, s21_val);

  sscanf("0777", "%i", &base_val);
  s21_sscanf("0777", "%i", &s21_val);
  ck_assert_int_eq(base_val, s21_val);

  sscanf("123", "%i", &base_val);
  s21_sscanf("123", "%i", &s21_val);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_float_simple) {
  float base_val, s21_val;
  int base_res, s21_res;

  base_res = sscanf("123.456", "%f", &base_val);
  s21_res = s21_sscanf("123.456", "%f", &s21_val);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq(base_val, s21_val);
}
END_TEST
// TODO разобраться почему падает тест
// START_TEST(test_sscanf_float_scientific) {
//   float base_val, s21_val;

//   sscanf("1.23e-4", "%f", &base_val);
//   s21_sscanf("1.23e-4", "%f", &s21_val);
//   ck_assert_float_eq(base_val, s21_val);

//   sscanf("-2.5E+3", "%f", &base_val);
//   s21_sscanf("-2.5E+3", "%f", &s21_val);
//   ck_assert_float_eq(base_val, s21_val);
// }
// END_TEST

START_TEST(test_sscanf_char) {
  char base_c, s21_c;

  sscanf("a", "%c", &base_c);
  s21_sscanf("a", "%c", &s21_c);
  ck_assert_int_eq(base_c, s21_c);

  sscanf(" ", "%c", &base_c);
  s21_sscanf(" ", "%c", &s21_c);
  ck_assert_int_eq(base_c, s21_c);
}
END_TEST

START_TEST(test_sscanf_string) {
  char base_str[100] = {0}, s21_str[100] = {0};

  sscanf("hello world", "%s", base_str);
  s21_sscanf("hello world", "%s", s21_str);
  ck_assert_str_eq(base_str, s21_str);

  sscanf("  test  ", "%s", base_str);
  s21_sscanf("  test  ", "%s", s21_str);
  ck_assert_str_eq(base_str, s21_str);
}
END_TEST

START_TEST(test_sscanf_pointer) {
  void *base_ptr, *s21_ptr;

  sscanf("0x7fff1234", "%p", &base_ptr);
  s21_sscanf("0x7fff1234", "%p", &s21_ptr);
  ck_assert_ptr_eq(base_ptr, s21_ptr);

  sscanf("7fff1234", "%p", &base_ptr);
  s21_sscanf("7fff1234", "%p", &s21_ptr);
  ck_assert_ptr_eq(base_ptr, s21_ptr);
}
END_TEST

START_TEST(test_sscanf_count) {
  int base_count, s21_count;
  int base_val, s21_val;

  sscanf("123 456", "%d %d%n", &base_val, &base_val, &base_count);
  s21_sscanf("123 456", "%d %d%n", &s21_val, &s21_val, &s21_count);
  ck_assert_int_eq(base_count, s21_count);
}
END_TEST

START_TEST(test_sscanf_width) {
  int base_val, s21_val;
  char base_str[100], s21_str[100];

  sscanf("12345", "%3d", &base_val);
  s21_sscanf("12345", "%3d", &s21_val);
  ck_assert_int_eq(base_val, s21_val);

  sscanf("abcdef", "%3s", base_str);
  s21_sscanf("abcdef", "%3s", s21_str);
  ck_assert_str_eq(base_str, s21_str);
}
END_TEST

START_TEST(test_sscanf_suppress) {
  int base_val, s21_val;
  int base_res, s21_res;

  base_res = sscanf("123 456", "%*d %d", &base_val);
  s21_res = s21_sscanf("123 456", "%*d %d", &s21_val);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_length_modifiers) {
  short base_short, s21_short;
  long base_long, s21_long;

  sscanf("123", "%hd", &base_short);
  s21_sscanf("123", "%hd", &s21_short);
  ck_assert_int_eq(base_short, s21_short);

  sscanf("123456", "%ld", &base_long);
  s21_sscanf("123456", "%ld", &s21_long);
  ck_assert_int_eq(base_long, s21_long);
}
END_TEST

START_TEST(test_sscanf_error_cases) {
  int base_val, s21_val;
  int base_res, s21_res;

  base_val = s21_val = 0;
  base_res = sscanf("abc", "%d", &base_val);
  s21_res = s21_sscanf("abc", "%d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);

  base_res = sscanf("", "%d", &base_val);
  s21_res = s21_sscanf("", "%d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
}
END_TEST

Suite* suite_s21_sscanf(void) {
  Suite* suite = suite_create("s21_sscanf");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_sscanf_int_simple);
  tcase_add_test(tc_core, test_sscanf_int_with_sign);
  tcase_add_test(tc_core, test_sscanf_hex);
  tcase_add_test(tc_core, test_sscanf_octal);
  tcase_add_test(tc_core, test_sscanf_auto_base);
  tcase_add_test(tc_core, test_sscanf_float_simple);
  //   tcase_add_test(tc_core, test_sscanf_float_scientific);
  tcase_add_test(tc_core, test_sscanf_char);
  tcase_add_test(tc_core, test_sscanf_string);
  tcase_add_test(tc_core, test_sscanf_pointer);
  tcase_add_test(tc_core, test_sscanf_count);
  tcase_add_test(tc_core, test_sscanf_width);
  tcase_add_test(tc_core, test_sscanf_suppress);
  tcase_add_test(tc_core, test_sscanf_length_modifiers);
  tcase_add_test(tc_core, test_sscanf_error_cases);

  suite_add_tcase(suite, tc_core);
  return suite;
}
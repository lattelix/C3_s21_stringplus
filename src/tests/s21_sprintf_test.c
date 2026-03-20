#include <check.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_flag_minus) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%-10d", 123);
  int r2 = sprintf(b2, "%-10d", 123);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_flag_plus) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%+d %+d", 123, -123);
  int r2 = sprintf(b2, "%+d %+d", 123, -123);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_flag_space) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "% d", 123);
  int r2 = sprintf(b2, "% d", 123);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_flag_zero) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%010d", 123);
  int r2 = sprintf(b2, "%010d", 123);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_flag_hash) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%#o %#x %#X", 10, 255, 255);
  int r2 = sprintf(b2, "%#o %#x %#X", 10, 255, 255);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_width_star) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%*d", 8, 123);
  int r2 = sprintf(b2, "%*d", 8, 123);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_width_star_negative) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%*d", -8, 123);
  int r2 = sprintf(b2, "%*d", -8, 123);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_precision_int) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%.5d", 42);
  int r2 = sprintf(b2, "%.5d", 42);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_precision_string) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%.3s", "School21");
  int r2 = sprintf(b2, "%.3s", "School21");

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_precision_star) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%.*f", 2, 3.14159);
  int r2 = sprintf(b2, "%.*f", 2, 3.14159);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_length_h_l) {
  char b1[100] = {0};
  char b2[100] = {0};

  short sh = -123;
  long lg = 1234567890L;

  int r1 = s21_sprintf(b1, "%hd %ld", sh, lg);
  int r2 = sprintf(b2, "%hd %ld", sh, lg);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_length_L_float) {
  char b1[100] = {0};
  char b2[100] = {0};

  long double ld = 3.141592653589793L;

  int r1 = s21_sprintf(b1, "%Lf", ld);
  int r2 = sprintf(b2, "%Lf", ld);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_f) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = 123.456789;

  int r1 = s21_sprintf(b1, "%.3f", val);
  int r2 = sprintf(b2, "%.3f", val);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_e_E) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = 123.456789;

  int r1 = s21_sprintf(b1, "%e %E", val, val);
  int r2 = sprintf(b2, "%e %E", val, val);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_g_G) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = 0.000012345;

  s21_sprintf(b1, "%g %G", val, val);
  sprintf(b2, "%g %G", val, val);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_g_exponents) {
  char b1[100] = {0};
  char b2[100] = {0};

  double small = 0.0000012345;
  double large = 1234567.0;

  int r1 = s21_sprintf(b1, "%.4g %.4G", small, large);
  int r2 = sprintf(b2, "%.4g %.4G", small, large);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_g_force_plus_sign) {
  char b1[100] = {0};
  char b2[100] = {0};

  double normal = 12.34;
  double exp_form = 0.0000012345;

  int r1 = s21_sprintf(b1, "%+g %+G", normal, exp_form);
  int r2 = sprintf(b2, "%+g %+G", normal, exp_form);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_unsigned_pointer_char_percent_and_n) {
  char b1[200] = {0};
  char b2[200] = {0};
  int n1 = -1;
  int n2 = -1;

  unsigned long ul = 123456789UL;
  unsigned int ui = 42U;
  void* ptr = (void*)b1;

  int r1 = s21_sprintf(b1, "%lu %u %p %c %% %nEND", ul, ui, ptr, 'A', &n1);
  int r2 = sprintf(b2, "%lu %u %p %c %% %nEND", ul, ui, ptr, 'A', &n2);

  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(n1, n2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_length_L_exp_and_g) {
  char b1[200] = {0};
  char b2[200] = {0};

  long double small = 0.00000123456789L;
  long double large = 1234567.89L;

  int r1 = s21_sprintf(b1, "%Le %Lg", small, large);
  int r2 = sprintf(b2, "%Le %Lg", small, large);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_combined_all) {
  char b1[200] = {0};
  char b2[200] = {0};

  int r1 = s21_sprintf(b1, "%-+10.5d | %#08x | %+10.3f", 123, 255, 3.14159);

  int r2 = sprintf(b2, "%-+10.5d | %#08x | %+10.3f", 123, 255, 3.14159);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_zero_precision_and_value) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%.0d", 0);
  int r2 = sprintf(b2, "%.0d", 0);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_large_frac) {
  char b1[100] = {0};
  char b2[100] = {0};

  int r1 = s21_sprintf(b1, "%.1f", 1.999);
  int r2 = sprintf(b2, "%.1f", 1.999);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_f_negative) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = -123.456789;

  int r1 = s21_sprintf(b1, "%.3f", val);
  int r2 = sprintf(b2, "%.3f", val);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_f_and_flag_space) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = 123.456789;

  int r1 = s21_sprintf(b1, "% .3f", val);
  int r2 = sprintf(b2, "% .3f", val);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_e_E_negative) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = -123.456789;

  int r1 = s21_sprintf(b1, "%e %E", val, val);
  int r2 = sprintf(b2, "%e %E", val, val);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_e_E_flags_plus_and_space) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = 123.456789;

  int r1 = s21_sprintf(b1, "%+e % E", val, val);
  int r2 = sprintf(b2, "%+e % E", val, val);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_g_G_negative) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = -0.000012345;

  s21_sprintf(b1, "%g %G", val, val);
  sprintf(b2, "%g %G", val, val);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_float_g_G_and_flag_space) {
  char b1[100] = {0};
  char b2[100] = {0};

  double val = 0.000012345;

  s21_sprintf(b1, "% g % G", val, val);
  sprintf(b2, "% g % G", val, val);
  ck_assert_str_eq(b1, b2);
}
END_TEST

Suite* suite_s21_sprintf(void) {
  Suite* s = suite_create("s21_sprintf");
  TCase* tc = tcase_create("Core");

  tcase_add_test(tc, test_flag_minus);
  tcase_add_test(tc, test_flag_plus);
  tcase_add_test(tc, test_flag_space);
  tcase_add_test(tc, test_flag_zero);
  tcase_add_test(tc, test_flag_hash);

  tcase_add_test(tc, test_width_star);
  tcase_add_test(tc, test_width_star_negative);
  tcase_add_test(tc, test_precision_int);
  tcase_add_test(tc, test_precision_string);
  tcase_add_test(tc, test_precision_star);

  tcase_add_test(tc, test_length_h_l);
  tcase_add_test(tc, test_length_L_float);

  tcase_add_test(tc, test_float_f);
  tcase_add_test(tc, test_float_e_E);
  tcase_add_test(tc, test_float_g_G);
  tcase_add_test(tc, test_float_g_exponents);
  tcase_add_test(tc, test_float_g_force_plus_sign);
  tcase_add_test(tc, test_unsigned_pointer_char_percent_and_n);
  tcase_add_test(tc, test_length_L_exp_and_g);

  tcase_add_test(tc, test_combined_all);

  tcase_add_test(tc, test_zero_precision_and_value);
  tcase_add_test(tc, test_large_frac);
  tcase_add_test(tc, test_float_f_negative);
  tcase_add_test(tc, test_float_f_and_flag_space);
  tcase_add_test(tc, test_float_e_E_negative);
  tcase_add_test(tc, test_float_e_E_flags_plus_and_space);
  tcase_add_test(tc, test_float_g_G_negative);
  tcase_add_test(tc, test_float_g_G_and_flag_space);

  suite_add_tcase(s, tc);
  return s;
}

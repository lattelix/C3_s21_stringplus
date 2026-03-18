#include <check.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "../s21_string.h"

START_TEST(test_sscanf_int_simple) {
  int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("123", "%d", &base_val);
  s21_res = s21_sscanf("123", "%d", &s21_val);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_int_with_sign) {
  int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("-123", "%d", &base_val);
  s21_res = s21_sscanf("-123", "%d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);

  base_val = s21_val = 100;
  base_res = sscanf("+456", "%d", &base_val);
  s21_res = s21_sscanf("+456", "%d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_hex) {
  unsigned int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("0xFF", "%X", &base_val);
  s21_res = s21_sscanf("0xFF", "%X", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_uint_eq(base_val, s21_val);

  base_val = s21_val = 100;
  base_res = sscanf("-0Xabc", "%x", &base_val);
  s21_res = s21_sscanf("-0Xabc", "%x", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_uint_eq(base_val, s21_val);

  base_val = s21_val = 100;
  base_res = sscanf("0abc", "%x", &base_val);
  s21_res = s21_sscanf("0abc", "%x", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_uint_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_octal) {
  unsigned int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("0777", "%o", &base_val);
  s21_res = s21_sscanf("0777", "%o", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_uint_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_auto_base) {
  int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("0xFF", "%i", &base_val);
  s21_res = s21_sscanf("0xFF", "%i", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);

  base_val = s21_val = 100;
  base_res = sscanf("-0X", "%i", &base_val);
  s21_res = s21_sscanf("-0X", "%i", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);

  base_val = s21_val = 100;
  base_res = sscanf("0777", "%i", &base_val);
  s21_res = s21_sscanf("0777", "%i", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);

  base_val = s21_val = 100;
  base_res = sscanf("123", "%i", &base_val);
  s21_res = s21_sscanf("123", "%i", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_float_simple) {
  float base_float = 100.0, s21_float = 100.0;
  long double base_ld = 100.0, s21_ld = 100.0;
  int base_res, s21_res;

  base_res = sscanf("123.456", "%f", &base_float);
  s21_res = s21_sscanf("123.456", "%f", &s21_float);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq(base_float, s21_float);

  base_float = s21_float = 100.0;
  base_res = sscanf("0abc", "%f", &base_float);
  s21_res = s21_sscanf("0abc", "%f", &s21_float);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_uint_eq(base_float, s21_float);

  base_res = sscanf("-0xabc", "%Lf", &base_ld);
  s21_res = s21_sscanf("-0xabc", "%Lf", &s21_ld);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_uint_eq(base_ld, s21_ld);
}
END_TEST

START_TEST(test_sscanf_float_scientific) {
  float base_val = 100.0, s21_val = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.23e-4", "%f", &base_val);
  s21_res = s21_sscanf("1.23e-4", "%f", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq(base_val, s21_val);

  base_val = s21_val = 100.0;
  base_res = sscanf("-2.5E+3", "%f", &base_val);
  s21_res = s21_sscanf("-2.5E+3", "%f", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_char) {
  char base_c = 100, s21_c = 100;
  int base_res, s21_res;

  base_res = sscanf("a", "%c", &base_c);
  s21_res = s21_sscanf("a", "%c", &s21_c);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_c, s21_c);

  base_c = s21_c = 100;
  base_res = sscanf(" ", "%c", &base_c);
  s21_res = s21_sscanf(" ", "%c", &s21_c);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_c, s21_c);
}
END_TEST

START_TEST(test_sscanf_string) {
  char base_str[10] = {0}, s21_str[10] = {0};
  int base_res, s21_res;

  base_res = sscanf("hello world", "%9s", base_str);
  s21_res = s21_sscanf("hello world", "%9s", s21_str);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_str_eq(base_str, s21_str);

  base_str[0] = s21_str[0] = 0;
  base_res = sscanf("  test  ", "%9s", base_str);
  s21_res = s21_sscanf("  test  ", "%9s", s21_str);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_str_eq(base_str, s21_str);
}
END_TEST

START_TEST(test_sscanf_pointer) {
  void *base_ptr = (void *)(uintptr_t)100, *s21_ptr = (void *)(uintptr_t)100;
  int base_res, s21_res;

  base_res = sscanf("0x7fff1234", "%p", &base_ptr);
  s21_res = s21_sscanf("0x7fff1234", "%p", &s21_ptr);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_ptr_eq(base_ptr, s21_ptr);

  base_ptr = s21_ptr = (void *)(uintptr_t)100;
  base_res = sscanf("7fff1234", "%p", &base_ptr);
  s21_res = s21_sscanf("7fff1234", "%p", &s21_ptr);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_ptr_eq(base_ptr, s21_ptr);
}
END_TEST

START_TEST(test_sscanf_count) {
  int base_count, s21_count;
  int base_val, s21_val;
  int base_res, s21_res;

  base_count = s21_count = base_val = s21_val = 100;
  base_res = sscanf("123 456", "%d %d%n", &base_val, &base_val, &base_count);
  s21_res = s21_sscanf("123 456", "%d %d%n", &s21_val, &s21_val, &s21_count);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_count, s21_count);
}
END_TEST

START_TEST(test_sscanf_width) {
  int base_val = 100, s21_val = 100;
  char base_str[10] = {0}, s21_str[10] = {0};
  int base_res, s21_res;

  base_res = sscanf("12345", "%3d", &base_val);
  s21_res = s21_sscanf("12345", "%3d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);

  base_res = sscanf("abcdef", "%3s", base_str);
  s21_res = s21_sscanf("abcdef", "%3s", s21_str);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_str_eq(base_str, s21_str);
}
END_TEST

START_TEST(test_sscanf_suppress) {
  int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("123 456", "%*d %d", &base_val);
  s21_res = s21_sscanf("123 456", "%*d %d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_length_modifiers) {
  short base_short = 100, s21_short = 100;
  long base_long = 100, s21_long = 100;
  int base_res, s21_res;

  base_res = sscanf("123", "%hd", &base_short);
  s21_res = s21_sscanf("123", "%hd", &s21_short);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_short, s21_short);

  base_res = sscanf("123456", "%ld", &base_long);
  s21_res = s21_sscanf("123456", "%ld", &s21_long);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_long, s21_long);
}
END_TEST

START_TEST(test_sscanf_error_cases) {
  int base_int = 100, s21_int = 100;
  float base_float = 100.0, s21_float = 100.0;
  char base_char = 100, s21_char = 100, base_str[10] = {0}, s21_str[10] = {0};
  int base_res, s21_res;

  base_res = sscanf("abc", "%d", &base_int);
  s21_res = s21_sscanf("abc", "%d", &s21_int);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_int, s21_int);

  base_int = s21_int = 100;
  base_res = sscanf("", "%d", &base_int);
  s21_res = s21_sscanf("", "%d", &s21_int);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_int, s21_int);

  base_res = sscanf(" ", "%f", &base_float);
  s21_res = s21_sscanf(" ", "%f", &s21_float);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq(base_float, s21_float);

  base_float = s21_float = 100.0;
  base_res = sscanf(" abc", "%f", &base_float);
  s21_res = s21_sscanf(" abc ", "%f", &s21_float);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq(base_float, s21_float);

  base_res = sscanf(" ", " %c", &base_char);
  s21_res = s21_sscanf(" ", " %c", &s21_char);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_char, s21_char);

  base_res = sscanf(" \t\n\v\f\r", "%9s", base_str);
  s21_res = s21_sscanf("", "%9s", s21_str);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_str_eq(base_str, s21_str);

  base_int = s21_int = 100;
  base_res = sscanf(" ", "a%d", &base_int);
  s21_res = s21_sscanf(" ", "a%d", &s21_int);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_int, s21_int);

  base_char = s21_char = 100;
  base_res = sscanf(" ", "%% %c", &base_char);
  s21_res = s21_sscanf(" ", "%% %c", &s21_char);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_int, s21_char);

  base_int = s21_int = 100;
  base_res = sscanf(" 10", "%%%d", &base_int);
  s21_res = s21_sscanf(" 10", "%%%d", &s21_int);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_int, s21_int);
}
END_TEST

START_TEST(test_sscanf_multiple_ints) {
  int base_a = 100, s21_a = 100;
  unsigned short base_b = 100, s21_b = 100;
  unsigned long base_c = 100, s21_c = 100;
  int base_res, s21_res;

  base_res = sscanf("123 456 789", "%d %hu %lx", &base_a, &base_b, &base_c);
  s21_res = s21_sscanf("123 456 789", "%d %hu %lx", &s21_a, &s21_b, &s21_c);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_b, s21_b);
  ck_assert_int_eq(base_c, s21_c);
}
END_TEST

START_TEST(test_sscanf_int_and_float) {
  int base_i = 100;
  float base_f = 100.0;
  int s21_i = 100;
  float s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("42 3.14", "%d %f", &base_i, &base_f);
  s21_res = s21_sscanf("42 3.14", "%d %f", &s21_i, &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_i, s21_i);
  ck_assert_float_eq(base_f, s21_f);
}
END_TEST

START_TEST(test_sscanf_int_and_string) {
  int base_i = 100;
  char base_s[10] = "init";
  int s21_i = 100;
  char s21_s[10] = "init";
  int base_res, s21_res;

  base_res = sscanf("42 hello", "%d %9s", &base_i, base_s);
  s21_res = s21_sscanf("42 hello", "%d %9s", &s21_i, s21_s);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_i, s21_i);
  ck_assert_str_eq(base_s, s21_s);
}
END_TEST

START_TEST(test_sscanf_hex_and_octal) {
  unsigned int base_x = 100, base_o = 100;
  unsigned int s21_x = 100, s21_o = 100;
  int base_res, s21_res;

  base_res = sscanf("0xFF 0777", "%x %o", &base_x, &base_o);
  s21_res = s21_sscanf("0xFF 0777", "%x %o", &s21_x, &s21_o);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_uint_eq(base_x, s21_x);
  ck_assert_uint_eq(base_o, s21_o);
}
END_TEST

START_TEST(test_sscanf_auto_base_mixed) {
  int base_a = 100, base_b = 100, base_c = 100;
  int s21_a = 100, s21_b = 100, s21_c = 100;
  int base_res, s21_res;

  base_res = sscanf("0xFF 0777 123", "%i %i %i", &base_a, &base_b, &base_c);
  s21_res = s21_sscanf("0xFF 0777 123", "%i %i %i", &s21_a, &s21_b, &s21_c);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_b, s21_b);
  ck_assert_int_eq(base_c, s21_c);
}
END_TEST

START_TEST(test_sscanf_count_middle) {
  int base_a = 100, base_b = 100, base_count = 100;
  int s21_a = 100, s21_b = 100, s21_count = 100;
  int base_res, s21_res;

  base_res = sscanf("123 456", "%d %n %d", &base_a, &base_count, &base_b);
  s21_res = s21_sscanf("123 456", "%d %n %d", &s21_a, &s21_count, &s21_b);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_b, s21_b);
  ck_assert_int_eq(base_count, s21_count);
}
END_TEST

START_TEST(test_sscanf_multiple_counts) {
  int base_a = 100, base_b = 100, base_c1 = 100, base_c2 = 100;
  int s21_a = 100, s21_b = 100, s21_c1 = 100, s21_c2 = 100;
  int base_res, s21_res;

  base_res = sscanf("123 456 789", "%d%n %d%n %d", &base_a, &base_c1, &base_b,
                    &base_c2, &base_b);
  s21_res = s21_sscanf("123 456 789", "%d%n %d%n %d", &s21_a, &s21_c1, &s21_b,
                       &s21_c2, &s21_b);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_c1, s21_c1);
  ck_assert_int_eq(base_c2, s21_c2);
}
END_TEST

START_TEST(test_sscanf_width_multiple) {
  int base_a = 100, base_b = 100;
  char base_s[10] = "init";
  int s21_a = 100, s21_b = 100;
  char s21_s[10] = "init";
  int base_res, s21_res;

  base_res = sscanf("12345 67890 abc", "%3d %4d %2s", &base_a, &base_b, base_s);
  s21_res = s21_sscanf("12345 67890 abc", "%3d %4d %2s", &s21_a, &s21_b, s21_s);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_b, s21_b);
  ck_assert_str_eq(base_s, s21_s);
}
END_TEST

START_TEST(test_sscanf_suppress_multiple) {
  int base_a = 100, base_b = 100;
  int s21_a = 100, s21_b = 100;
  int base_res, s21_res;

  base_res = sscanf("123 456 789", "%*d %*c%d %*d", &base_a);
  s21_res = s21_sscanf("123 456 789", "%*d %*c%d %*d", &s21_a);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);

  base_a = base_b = s21_a = s21_b = 100;
  base_res =
      sscanf("0.34E1 123 456 789", "%*f %*2s%d %*d %d", &base_a, &base_b);
  s21_res =
      s21_sscanf("0.34E1 123 456 789", "%*f %*2s%d %*d %d", &s21_a, &s21_b);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_b, s21_b);
}
END_TEST

START_TEST(test_sscanf_tricky_mixed_chars) {
  int base_a = 100, base_b = 100;
  int s21_a = 100, s21_b = 100;
  int base_res, s21_res;

  base_res = sscanf("123x456", "%d %d", &base_a, &base_b);
  s21_res = s21_sscanf("123x456", "%d %d", &s21_a, &s21_b);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_b, s21_b);
}
END_TEST

START_TEST(test_sscanf_tricky_hex_with_garbage) {
  unsigned int base_x = 100, s21_x = 100;
  int base_res, s21_res;

  base_res = sscanf("0xGFF", "%x", &base_x);
  s21_res = s21_sscanf("0xGFF", "%x", &s21_x);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_uint_eq(base_x, s21_x);
}
END_TEST

START_TEST(test_sscanf_tricky_float_with_garbage) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.2.3.4", "%f", &base_f);
  s21_res = s21_sscanf("1.2.3.4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq(base_f, s21_f);
}
END_TEST

START_TEST(test_sscanf_tricky_multiple_decimals) {
  float base_f1 = 100.0, base_f2 = 100.0;
  float s21_f1 = 100.0, s21_f2 = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.2.3.4 5.6.7.8", "%f %f", &base_f1, &base_f2);
  s21_res = s21_sscanf("1.2.3.4 5.6.7.8", "%f %f", &s21_f1, &s21_f2);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq(base_f1, s21_f1);
  ck_assert_float_eq(base_f2, s21_f2);
}
END_TEST

START_TEST(test_sscanf_tricky_sign_after_number) {
  int base_a = 100, base_b = 100;
  int s21_a = 100, s21_b = 100;
  int base_res, s21_res;

  base_res = sscanf("123-456", "%d %d", &base_a, &base_b);
  s21_res = s21_sscanf("123-456", "%d %d", &s21_a, &s21_b);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_b, s21_b);
}
END_TEST

START_TEST(test_sscanf_tricky_plus_in_string) {
  int base_a = 100, base_b = 100;
  char base_c = 'x';
  int s21_a = 100, s21_b = 100;
  char s21_c = 'x';
  int base_res, s21_res;

  base_res = sscanf("123+456", "%d%c%d", &base_a, &base_c, &base_b);
  s21_res = s21_sscanf("123+456", "%d%c%d", &s21_a, &s21_c, &s21_b);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_c, s21_c);
  ck_assert_int_eq(base_b, s21_b);
}
END_TEST

START_TEST(test_sscanf_tricky_whitespace_after_sign) {
  int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("- 123", "%d", &base_val);
  s21_res = s21_sscanf("- 123", "%d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_tricky_overflow) {
  int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("999999999999999999999", "%d", &base_val);
  s21_res = s21_sscanf("999999999999999999999", "%d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert(1);
}
END_TEST

START_TEST(test_sscanf_boundary_int_max) {
  int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("2147483647", "%d", &base_val);
  s21_res = s21_sscanf("2147483647", "%d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_boundary_int_min) {
  int base_val = 100, s21_val = 100;
  int base_res, s21_res;

  base_res = sscanf("-2147483648", "%d", &base_val);
  s21_res = s21_sscanf("-2147483648", "%d", &s21_val);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_val, s21_val);
}
END_TEST

START_TEST(test_sscanf_all_types) {
  int base_i = 100;
  unsigned int base_u = 100, base_x = 100;
  float base_f = 100.0;
  char base_c = 'x';
  char base_s[10] = "init";
  void* base_p = (void*)0x123;
  int base_n = 100;

  int s21_i = 100;
  unsigned int s21_u = 100, s21_x = 100;
  float s21_f = 100.0;
  char s21_c = 'x';
  char s21_s[10] = "init";
  void* s21_p = (void*)0x123;
  int s21_n = 100;

  int base_res, s21_res;

  base_res = sscanf("%42 0xFF 0777 3.14 a hello 0x7fff 123",
                    "%% %d %u %x %f %c %9s %p %n", &base_i, &base_u, &base_x,
                    &base_f, &base_c, base_s, &base_p, &base_n);

  s21_res = s21_sscanf("%42 0xFF 0777 3.14 a hello 0x7fff 123",
                       "%% %d %u %x %f %c %9s %p %n", &s21_i, &s21_u, &s21_x,
                       &s21_f, &s21_c, s21_s, &s21_p, &s21_n);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_i, s21_i);
  ck_assert_uint_eq(base_u, s21_u);
  ck_assert_uint_eq(base_x, s21_x);
  ck_assert_float_eq(base_f, s21_f);
  ck_assert_int_eq(base_c, s21_c);
  ck_assert_str_eq(base_s, s21_s);
  ck_assert_ptr_eq(base_p, s21_p);
  ck_assert_int_eq(base_n, s21_n);
}
END_TEST

START_TEST(test_sscanf_float_exponent_without_fraction) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1e4", "%f", &base_f);
  s21_res = s21_sscanf("1e4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_float_exponent_without_integer) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf(".23e4", "%f", &base_f);
  s21_res = s21_sscanf(".23e4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_float_exponent_uppercase) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.23E4", "%f", &base_f);
  s21_res = s21_sscanf("1.23E4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_float_exponent_negative_base) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("-1.23e-4", "%f", &base_f);
  s21_res = s21_sscanf("-1.23e-4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_hex_float_p_exponent_simple) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0x1.23p4", "%f", &base_f);
  s21_res = s21_sscanf("0x1.23p4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_hex_float_p_exponent_positive) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0x1.23p+4", "%f", &base_f);
  s21_res = s21_sscanf("0x1.23p+4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_hex_float_p_exponent_negative) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0x1.23p-4", "%f", &base_f);
  s21_res = s21_sscanf("0x1.23p-4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_hex_float_without_fraction) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0x1p4", "%f", &base_f);
  s21_res = s21_sscanf("0x1p4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_hex_float_without_integer) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0x.23p4", "%f", &base_f);
  s21_res = s21_sscanf("0x.23p4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_hex_float_uppercase) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0X1.23P4", "%f", &base_f);
  s21_res = s21_sscanf("0X1.23P4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_hex_float_negative_base) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("-0x1.23p-4", "%f", &base_f);
  s21_res = s21_sscanf("-0x1.23p-4", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_multiple_exponents) {
  float base_f1 = 100.0, base_f2 = 100.0, base_f3 = 100.0;
  float s21_f1 = 100.0, s21_f2 = 100.0, s21_f3 = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.23e4 5.67e-8 9.01E+2", "%f %f %f", &base_f1, &base_f2,
                    &base_f3);
  s21_res = s21_sscanf("1.23e4 5.67e-8 9.01E+2", "%f %f %f", &s21_f1, &s21_f2,
                       &s21_f3);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f1, s21_f1, 0.0001);
  ck_assert_float_eq_tol(base_f2, s21_f2, 0.0001);
  ck_assert_float_eq_tol(base_f3, s21_f3, 0.0001);
}
END_TEST

START_TEST(test_sscanf_multiple_hex_exponents) {
  float base_f1 = 100.0, base_f2 = 100.0, base_f3 = 100.0;
  float s21_f1 = 100.0, s21_f2 = 100.0, s21_f3 = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0x1.23p4 0x5.67p-8 0x9.01P+2", "%f %f %f", &base_f1,
                    &base_f2, &base_f3);
  s21_res = s21_sscanf("0x1.23p4 0x5.67p-8 0x9.01P+2", "%f %f %f", &s21_f1,
                       &s21_f2, &s21_f3);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f1, s21_f1, 0.0001);
  ck_assert_float_eq_tol(base_f2, s21_f2, 0.0001);
  ck_assert_float_eq_tol(base_f3, s21_f3, 0.0001);
}
END_TEST

START_TEST(test_sscanf_tricky_exponent_without_digits) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.23e", "%f", &base_f);
  s21_res = s21_sscanf("1.23e", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_tricky_exponent_with_sign_only) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.23e-", "%f", &base_f);
  s21_res = s21_sscanf("1.23e-", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_tricky_exponent_with_garbage) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.23e4xyz", "%f", &base_f);
  s21_res = s21_sscanf("1.23e4xyz", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_tricky_hex_exponent_with_garbage) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0x1.23p4xyz", "%f", &base_f);
  s21_res = s21_sscanf("0x1.23p4xyz", "%f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_tricky_exponent_after_float) {
  float base_f1 = 100.0, base_f2 = 100.0;
  float s21_f1 = 100.0, s21_f2 = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.23e4 5.67", "%f %f", &base_f1, &base_f2);
  s21_res = s21_sscanf("1.23e4 5.67", "%f %f", &s21_f1, &s21_f2);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f1, s21_f1, 0.0001);
  ck_assert_float_eq_tol(base_f2, s21_f2, 0.0001);
}
END_TEST

START_TEST(test_sscanf_exponent_with_width) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("1.23e-4", "%4f", &base_f);
  s21_res = s21_sscanf("1.23e-4", "%4f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_hex_exponent_with_width) {
  float base_f = 100.0, s21_f = 100.0;
  int base_res, s21_res;

  base_res = sscanf("0x1.23p-4", "%6f", &base_f);
  s21_res = s21_sscanf("0x1.23p-4", "%6f", &s21_f);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_float_eq_tol(base_f, s21_f, 0.0001);
}
END_TEST

START_TEST(test_sscanf_EOF_and_positive_count) {
  int base_a = 100, base_b = 100, s21_a = 100, s21_b = 100;
  int base_res, s21_res;

  base_res = sscanf("123  ", "%d%d", &base_a, &base_b);
  s21_res = s21_sscanf("123  ", "%d%d", &s21_a, &s21_b);

  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_a, s21_a);
  ck_assert_int_eq(base_b, s21_b);
}
END_TEST

START_TEST(test_sscanf_char_with_width) {
  char base_buf[30] = {0}, s21_buf[30] = {0};
  int base_res, s21_res;

  base_res = sscanf("123 hello", "%7c", base_buf);
  s21_res = s21_sscanf("123 hello", "%7c", s21_buf);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_str_eq(base_buf, s21_buf);
  memset(base_buf, 0, sizeof(base_buf));
  memset(s21_buf, 0, sizeof(s21_buf));

  base_res = sscanf("123 hello", "%20c", base_buf);
  s21_res = s21_sscanf("123 hello", "%20c", s21_buf);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_str_eq(base_buf, s21_buf);
}
END_TEST

START_TEST(test_sscanf_symbols_in_format) {
  int base_int = 100, s21_int = 100;
  int base_res, s21_res;
  base_res = sscanf("init1234", "init%d", &base_int);
  s21_res = s21_sscanf("init1234", "init%d", &s21_int);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_int, s21_int);
}
END_TEST
// TODO Нужен ли этот тест?
// START_TEST(test_sscanf_unknown_spec) {
//   int base_a = 100, base_b = 100, s21_a = 100, s21_b = 100;
//   int base_res, s21_res;

//   base_res = sscanf("123 456", "%d %w %d", &base_a, &base_b);
//   s21_res = s21_sscanf("123 456", "%d %w %d", &s21_a, &s21_b);
//   ck_assert_int_eq(base_res, s21_res);
//   ck_assert_int_eq(base_a, s21_a);
//   ck_assert_int_eq(base_b, s21_b);
// }
// END_TEST

START_TEST(test_sscanf_wchar) {
  wchar_t base_str[10] = {0}, s21_str[10] = {0}, base_ch, s21_ch;
  int base_res, s21_res;

  base_res = sscanf("123 hello", "%6ls %lc", base_str, &base_ch);
  s21_res = s21_sscanf("123 hello", "%6ls %lc", s21_str, &s21_ch);
  ck_assert_int_eq(base_res, s21_res);
  ck_assert_int_eq(base_ch, s21_ch);
  ck_assert(wcscmp(base_str, s21_str) == 0);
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
  tcase_add_test(tc_core, test_sscanf_float_scientific);
  tcase_add_test(tc_core, test_sscanf_char);
  tcase_add_test(tc_core, test_sscanf_string);
  tcase_add_test(tc_core, test_sscanf_pointer);
  tcase_add_test(tc_core, test_sscanf_count);
  tcase_add_test(tc_core, test_sscanf_width);
  tcase_add_test(tc_core, test_sscanf_suppress);
  tcase_add_test(tc_core, test_sscanf_length_modifiers);
  tcase_add_test(tc_core, test_sscanf_error_cases);

  tcase_add_test(tc_core, test_sscanf_multiple_ints);
  tcase_add_test(tc_core, test_sscanf_int_and_float);
  tcase_add_test(tc_core, test_sscanf_int_and_string);
  tcase_add_test(tc_core, test_sscanf_hex_and_octal);
  tcase_add_test(tc_core, test_sscanf_auto_base_mixed);
  tcase_add_test(tc_core, test_sscanf_count_middle);
  tcase_add_test(tc_core, test_sscanf_multiple_counts);
  tcase_add_test(tc_core, test_sscanf_width_multiple);
  tcase_add_test(tc_core, test_sscanf_suppress_multiple);

  tcase_add_test(tc_core, test_sscanf_tricky_mixed_chars);
  tcase_add_test(tc_core, test_sscanf_tricky_hex_with_garbage);
  tcase_add_test(tc_core, test_sscanf_tricky_float_with_garbage);
  tcase_add_test(tc_core, test_sscanf_tricky_multiple_decimals);
  tcase_add_test(tc_core, test_sscanf_tricky_sign_after_number);
  tcase_add_test(tc_core, test_sscanf_tricky_plus_in_string);
  tcase_add_test(tc_core, test_sscanf_tricky_whitespace_after_sign);
  tcase_add_test(tc_core, test_sscanf_tricky_overflow);

  tcase_add_test(tc_core, test_sscanf_boundary_int_max);
  tcase_add_test(tc_core, test_sscanf_boundary_int_min);

  tcase_add_test(tc_core, test_sscanf_all_types);

  tcase_add_test(tc_core, test_sscanf_float_exponent_without_fraction);
  tcase_add_test(tc_core, test_sscanf_float_exponent_without_integer);
  tcase_add_test(tc_core, test_sscanf_float_exponent_uppercase);
  tcase_add_test(tc_core, test_sscanf_float_exponent_negative_base);

  tcase_add_test(tc_core, test_sscanf_hex_float_p_exponent_simple);
  tcase_add_test(tc_core, test_sscanf_hex_float_p_exponent_positive);
  tcase_add_test(tc_core, test_sscanf_hex_float_p_exponent_negative);
  tcase_add_test(tc_core, test_sscanf_hex_float_without_fraction);
  tcase_add_test(tc_core, test_sscanf_hex_float_without_integer);
  tcase_add_test(tc_core, test_sscanf_hex_float_uppercase);
  tcase_add_test(tc_core, test_sscanf_hex_float_negative_base);

  tcase_add_test(tc_core, test_sscanf_multiple_exponents);
  tcase_add_test(tc_core, test_sscanf_multiple_hex_exponents);

  tcase_add_test(tc_core, test_sscanf_tricky_exponent_without_digits);
  tcase_add_test(tc_core, test_sscanf_tricky_exponent_with_sign_only);
  tcase_add_test(tc_core, test_sscanf_tricky_exponent_with_garbage);
  tcase_add_test(tc_core, test_sscanf_tricky_hex_exponent_with_garbage);
  tcase_add_test(tc_core, test_sscanf_tricky_exponent_after_float);

  tcase_add_test(tc_core, test_sscanf_exponent_with_width);
  tcase_add_test(tc_core, test_sscanf_hex_exponent_with_width);

  tcase_add_test(tc_core, test_sscanf_EOF_and_positive_count);
  tcase_add_test(tc_core, test_sscanf_char_with_width);
  tcase_add_test(tc_core, test_sscanf_symbols_in_format);
  // tcase_add_test(tc_core, test_sscanf_unknown_spec);
  tcase_add_test(tc_core, test_sscanf_wchar);

  suite_add_tcase(suite, tc_core);
  return suite;
}

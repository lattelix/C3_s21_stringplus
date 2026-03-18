#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_memchr_found_begin) {
  char str[] = "Hello, world!";
  int c = 'H';
  s21_size n = strlen(str) + 1;
  void* expected = str;
  void* result = s21_memchr(str, c, n);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_found_middle) {
  char str[] = "Hello, world!";
  int c = 'w';
  s21_size n = strlen(str) + 1;
  void* expected = strchr(str, c);
  void* result = s21_memchr(str, c, n);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_found_end_null) {
  char str[] = "Hello";
  int c = '\0';
  s21_size n = strlen(str) + 1;
  void* expected = str + strlen(str);
  void* result = s21_memchr(str, c, n);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_found_end) {
  char str[] = "Hello";
  int c = 'o';
  s21_size n = strlen(str);
  void* expected = memchr(str, c, n);
  void* result = s21_memchr(str, c, n);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_not_found) {
  const char str[] = "Hello";
  int c = 'x';
  s21_size n = strlen(str);
  void* result = s21_memchr(str, c, n);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_memchr_zero_length) {
  const char str[] = "Hello";
  int c = 'H';
  s21_size n = 0;
  void* result = s21_memchr(str, c, n);
  ck_assert_ptr_null(result);
}
END_TEST

START_TEST(test_memchr_unsigned_char) {
  unsigned char buf[] = {0x12, 0x34, 0x56, 0x78};
  int c = 0x34;
  s21_size n = sizeof(buf);
  void* expected = buf + 1;
  void* result = s21_memchr(buf, c, n);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_c_above_255) {
  char str[] = "abc";
  int c = 0x100 + 'b';
  s21_size n = strlen(str);
  void* expected = str + 1;
  void* result = s21_memchr(str, c, n);
  ck_assert_ptr_eq(result, expected);
}
END_TEST

Suite* suite_s21_memchr(void) {
  Suite* suite = suite_create("s21_memchr");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_memchr_found_begin);
  tcase_add_test(tc_core, test_memchr_found_middle);
  tcase_add_test(tc_core, test_memchr_found_end);
  tcase_add_test(tc_core, test_memchr_found_end_null);
  tcase_add_test(tc_core, test_memchr_not_found);
  tcase_add_test(tc_core, test_memchr_zero_length);
  tcase_add_test(tc_core, test_memchr_unsigned_char);
  tcase_add_test(tc_core, test_memchr_c_above_255);

  suite_add_tcase(suite, tc_core);

  return suite;
}

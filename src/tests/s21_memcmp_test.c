#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

static int sign(int x) { return (x > 0) - (x < 0); }

START_TEST(test_memcmp_equal) {
  char str1[] = "Hello";
  char str2[] = "Hello";
  s21_size n = strlen(str1) + 1;
  int result = s21_memcmp(str1, str2, n);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_memcmp_diff_first) {
  char str1[] = "axxx";
  char str2[] = "bxxx";
  s21_size n = 4;
  int result = s21_memcmp(str1, str2, n);
  ck_assert_int_lt(result, 0);
}
END_TEST

START_TEST(test_memcmp_diff_middle) {
  char str1[] = "abXd";
  char str2[] = "abYd";
  s21_size n = 4;
  int result = s21_memcmp(str1, str2, n);
  ck_assert_int_lt(result, 0);
}
END_TEST

START_TEST(test_memcmp_diff_end) {
  char str1[] = "abcZ";
  char str2[] = "abca";
  s21_size n = 4;
  int result = s21_memcmp(str1, str2, n);
  ck_assert_int_lt(result, 0);
}
END_TEST

START_TEST(test_memcmp_prefix) {
  char str1[] = "abc";
  char str2[] = "abcdef";
  s21_size n = 3;
  int result = s21_memcmp(str1, str2, n);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_memcmp_zero_len) {
  char str1[] = "abc";
  char str2[] = "def";
  s21_size n = 0;
  int result = s21_memcmp(str1, str2, n);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_memcmp_unsigned_char) {
  unsigned char buf1[] = {0xFE, 0x01};
  unsigned char buf2[] = {0xFF, 0x01};
  s21_size n = 2;
  int result = s21_memcmp(buf1, buf2, n);
  ck_assert_int_lt(result, 0);
}
END_TEST

START_TEST(test_memcmp_first_greater) {
  unsigned char buf1[] = {0xFF, 0x00};
  unsigned char buf2[] = {0xFE, 0x00};
  s21_size n = 2;
  int result = s21_memcmp(buf1, buf2, n);
  ck_assert_int_gt(result, 0);
}
END_TEST

START_TEST(test_memcmp_signed_char) {
  signed char str1[] = {-1, 0};
  unsigned char str2[] = {0xFF, 0};
  s21_size n = 2;
  int result = s21_memcmp(str1, str2, n);
  ck_assert_int_eq(result, 0);
}
END_TEST

// TODO Тут был интересный момент - в примерно 1% тестов тест не проходил
// (tests/s21_memcmp_test.c:100:F:Core:test_memcmp_vs_std:0: Assertion
// 'my_result == std_result' failed: my_result == 5, std_result == 1). Скорее
// всего это связано с некорректным выбором версии функции или оптимизации.
// Стандарт языка не предписывает возвращать разность, важен только знак.
// Возможно иногда при оптимизации ставится вариант возвращающий только +-1 а не
// разность. Просто интересная штука на подумать
START_TEST(test_memcmp_vs_std) {
  char str1[] = "Hello, world!";
  char str2[] = "Hello, world!";
  s21_size n = strlen(str1) + 1;
  int std_result = memcmp(str1, str2, n);
  int my_result = s21_memcmp(str1, str2, n);
  ck_assert_int_eq(sign(my_result), sign(std_result));

  char str3[] = "Hello, world!";
  char str4[] = "Hello, rowld!";
  std_result = memcmp(str3, str4, n);
  my_result = s21_memcmp(str3, str4, n);
  ck_assert_int_eq(sign(my_result), sign(std_result));

  std_result = memcmp(str4, str3, n);
  my_result = s21_memcmp(str4, str3, n);
  ck_assert_int_eq(sign(my_result), sign(std_result));
}
END_TEST

Suite *suite_s21_memcmp(void) {
  Suite *suite = suite_create("s21_memcmp");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_memcmp_equal);
  tcase_add_test(tc_core, test_memcmp_diff_first);
  tcase_add_test(tc_core, test_memcmp_diff_middle);
  tcase_add_test(tc_core, test_memcmp_diff_end);
  tcase_add_test(tc_core, test_memcmp_prefix);
  tcase_add_test(tc_core, test_memcmp_zero_len);
  tcase_add_test(tc_core, test_memcmp_unsigned_char);
  tcase_add_test(tc_core, test_memcmp_first_greater);
  tcase_add_test(tc_core, test_memcmp_signed_char);
  tcase_add_test(tc_core, test_memcmp_vs_std);

  suite_add_tcase(suite, tc_core);

  return suite;
}

#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_memcpy_zero_len) {
  const char src[] = "Hello";
  char dst[10] = {0};
  char* result = s21_memcpy(dst, src, 0);
  ck_assert_ptr_eq(result, dst);
  ck_assert_int_eq(dst[0], 0);
}
END_TEST

START_TEST(test_memcpy_full_string) {
  char src[] = "Hello, world!";
  char dst[50] = {0};
  s21_size n = strlen(src) + 1;
  char* result = s21_memcpy(dst, src, n);
  ck_assert_ptr_eq(result, dst);
  for (s21_size i = 0; i < n; i++) {
    ck_assert_int_eq(dst[i], src[i]);
  }
}
END_TEST

START_TEST(test_memcpy_partial) {
  char src[] = "Hello, world!";
  char dst[50] = {0};
  s21_size n = 5;
  char* result = s21_memcpy(dst, src, n);
  ck_assert_ptr_eq(result, dst);
  for (s21_size i = 0; i < n; i++) {
    ck_assert_int_eq(dst[i], src[i]);
  }

  ck_assert_int_eq(dst[n], 0);
}
END_TEST

START_TEST(test_memcpy_int_array) {
  int src[] = {1, 2, 3, 4, 5};
  int dst[5] = {0};
  s21_size n = sizeof(src);
  int* result = s21_memcpy(dst, src, n);
  ck_assert_ptr_eq(result, dst);
  for (size_t i = 0; i < 5; i++) {
    ck_assert_int_eq(dst[i], src[i]);
  }
}
END_TEST

START_TEST(test_memcpy_large) {
  char src[1000];
  char dst[1000] = {0};
  for (int i = 0; i < 1000; i++) {
    src[i] = i % 256;
  }
  s21_size n = sizeof(src);
  char* result = s21_memcpy(dst, src, n);
  ck_assert_ptr_eq(result, dst);
  for (s21_size i = 0; i < n; i++) {
    ck_assert_int_eq(dst[i], src[i]);
  }
}
END_TEST

START_TEST(test_memcpy_unsigned_char) {
  unsigned char src[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xFF};
  unsigned char dst[8] = {0};
  s21_size n = sizeof(src);
  unsigned char* result = s21_memcpy(dst, src, n);
  ck_assert_ptr_eq(result, dst);
  for (s21_size i = 0; i < n; i++) {
    ck_assert_int_eq(dst[i], src[i]);
  }
}
END_TEST

START_TEST(test_memcpy_one_byte) {
  const char src[] = "A";
  char dst[2] = {0};
  s21_size n = 1;
  char* result = s21_memcpy(dst, src, n);
  ck_assert_ptr_eq(result, dst);
  ck_assert_int_eq(dst[0], 'A');
  ck_assert_int_eq(dst[1], 0);
}
END_TEST

Suite* suite_s21_memcpy(void) {
  Suite* suite = suite_create("s21_memcpy");
  TCase* tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_memcpy_zero_len);
  tcase_add_test(tc_core, test_memcpy_full_string);
  tcase_add_test(tc_core, test_memcpy_partial);
  tcase_add_test(tc_core, test_memcpy_int_array);
  tcase_add_test(tc_core, test_memcpy_large);
  tcase_add_test(tc_core, test_memcpy_unsigned_char);
  tcase_add_test(tc_core, test_memcpy_one_byte);

  suite_add_tcase(suite, tc_core);

  return suite;
}

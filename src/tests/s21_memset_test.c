#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

START_TEST(test_memset_zero) {
  char buf[10] = "Hello";
  s21_size n = 5;
  void *result = s21_memset(buf, 0, n);
  ck_assert_ptr_eq(result, buf);
  for (s21_size i = 0; i < n; i++) {
    ck_assert_int_eq(buf[i], 0);
  }
}
END_TEST

START_TEST(test_memset_fill_char) {
  char buf[20];
  for (int i = 0; i < 20; i++) buf[i] = i + 1;

  int c = 'X';
  s21_size n = 10;
  char *result = s21_memset(buf, c, n);
  ck_assert_ptr_eq(result, buf);

  for (s21_size i = 0; i < n; i++) {
    ck_assert_int_eq(buf[i], c);
  }
  for (s21_size i = n; i < 20; i++) {
    ck_assert_int_eq(buf[i], i + 1);
  }
}
END_TEST

START_TEST(test_memset_zero_len) {
  char buf[10] = "123456789";
  char original[10];
  memcpy(original, buf, 10);

  void *result = s21_memset(buf, 'A', 0);
  ck_assert_ptr_eq(result, buf);
  for (int i = 0; i < 10; i++) {
    ck_assert_int_eq(buf[i], original[i]);
  }
}
END_TEST

START_TEST(test_memset_full) {
  unsigned char buf[256];
  int c = 0xAB;
  s21_size n = sizeof(buf);
  unsigned char *result = s21_memset(buf, c, n);
  ck_assert_ptr_eq(result, buf);
  for (s21_size i = 0; i < n; i++) {
    ck_assert_int_eq(buf[i], (unsigned char)c);
  }
}
END_TEST

START_TEST(test_memset_edge_values) {
  unsigned char buf[10];
  struct {
    int c;
    unsigned char expected;
  } tests[] = {
      {0, 0},     {255, 255}, {127, 127},
      {128, 128}, {-1, 255},  {0x100 + 0x42, 0x42},
  };
  for (size_t t = 0; t < sizeof(tests) / sizeof(tests[0]); t++) {
    for (int i = 0; i < 10; i++) buf[i] = 0;
    s21_memset(buf, tests[t].c, 5);
    for (int i = 0; i < 5; i++) {
      ck_assert_int_eq(buf[i], tests[t].expected);
    }
  }
}
END_TEST

START_TEST(test_memset_int_array) {
  int arr[5] = {0x12345678, 0x9ABCDEF0, 0, 0, 0};
  unsigned char byte_val = 0xAA;
  s21_memset(arr, byte_val, 8);

  unsigned char *bytes = (unsigned char *)arr;
  for (int i = 0; i < 8; i++) {
    ck_assert_int_eq(bytes[i], byte_val);
  }
  for (s21_size i = 8; i < sizeof(arr); i++) {
    ck_assert_int_eq(bytes[i], 0);
  }
}
END_TEST

START_TEST(test_memset_vs_std) {
  char buf1[50];
  char buf2[50];

  for (int i = 0; i < 50; i++) buf1[i] = i % 256;
  memcpy(buf2, buf1, 50);

  int c = 0x55;
  s21_size n = 30;
  s21_memset(buf1, c, n);
  memset(buf2, c, n);
  ck_assert_mem_eq(buf1, buf2, 50);
}
END_TEST

START_TEST(test_memset_large) {
  size_t large_size = 1024 * 1024;
  unsigned char *buf = (unsigned char *)malloc(large_size);
  ck_assert_ptr_nonnull(buf);
  for (size_t i = 0; i < large_size; i++) buf[i] = i % 256;

  int c = 0x7E;
  s21_memset(buf, c, large_size);

  for (size_t i = 0; i < large_size; i++) {
    ck_assert_int_eq(buf[i], c);
  }
  free(buf);
}
END_TEST

START_TEST(test_memset_negative_char) {
  char buf[10] = {0};
  int c = -50;
  s21_memset(buf, c, 5);
  for (int i = 0; i < 5; i++) {
    ck_assert_int_eq((unsigned char)buf[i], 206);
  }
}
END_TEST

Suite *suite_s21_memset(void) {
  Suite *suite = suite_create("s21_memset");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_memset_fill_char);
  tcase_add_test(tc_core, test_memset_zero_len);
  tcase_add_test(tc_core, test_memset_full);
  tcase_add_test(tc_core, test_memset_edge_values);
  tcase_add_test(tc_core, test_memset_int_array);
  tcase_add_test(tc_core, test_memset_vs_std);
  tcase_add_test(tc_core, test_memset_large);
  tcase_add_test(tc_core, test_memset_negative_char);
  tcase_add_test(tc_core, test_memset_zero);

  suite_add_tcase(suite, tc_core);

  return suite;
}
#include <check.h>
#include <stdlib.h>

Suite* suite_s21_memchr(void);
Suite* suite_s21_memcmp(void);
Suite* suite_s21_memcpy(void);
Suite* suite_s21_memset(void);
Suite* suite_s21_strncat(void);
Suite* suite_s21_strchr(void);
Suite* suite_s21_strstr(void);
Suite* suite_s21_strrchr(void);
Suite* suite_s21_strtok(void);
Suite* suite_s21_strncmp(void);
Suite* suite_s21_strncpy(void);
Suite* suite_s21_strcspn(void);
Suite* suite_s21_strpbrk(void);
Suite* suite_s21_strerror(void);
Suite* suite_s21_to_upper(void);
Suite* suite_s21_to_lower(void);
Suite* suite_s21_insert(void);
Suite* suite_s21_trim(void);
Suite* suite_s21_sprintf(void);
Suite* suite_s21_sscanf(void);

int main(void) {
  int number_failed;
  SRunner* sr = srunner_create(NULL);

  srunner_add_suite(sr, suite_s21_memchr());
  srunner_add_suite(sr, suite_s21_memcmp());
  srunner_add_suite(sr, suite_s21_memcpy());
  srunner_add_suite(sr, suite_s21_memset());
  srunner_add_suite(sr, suite_s21_strncat());
  srunner_add_suite(sr, suite_s21_strchr());
  srunner_add_suite(sr, suite_s21_strrchr());
  srunner_add_suite(sr, suite_s21_strstr());
  srunner_add_suite(sr, suite_s21_strtok());
  srunner_add_suite(sr, suite_s21_strncmp());
  srunner_add_suite(sr, suite_s21_strncpy());
  srunner_add_suite(sr, suite_s21_strcspn());
  srunner_add_suite(sr, suite_s21_strpbrk());
  srunner_add_suite(sr, suite_s21_strerror());
  srunner_add_suite(sr, suite_s21_to_upper());
  srunner_add_suite(sr, suite_s21_to_lower());
  srunner_add_suite(sr, suite_s21_insert());
  srunner_add_suite(sr, suite_s21_trim());
  srunner_add_suite(sr, suite_s21_sprintf());
  srunner_add_suite(sr, suite_s21_sscanf());

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

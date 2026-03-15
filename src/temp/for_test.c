#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
// #include <string.h>
// #include <wchar.h>

#include "../s21_string.h"

void testing(int mode);

int main(void) {
  puts("=== Start ===");
  testing(2);
  testing(3);
  int pos = 100;
  wchar_t s[20] = {0}, ch = 0;
  int res = sscanf("  abc de ", " %*2c%n%ls%*2s%lc", &pos, s, &ch);
  printf("base res = %d, s = '%ls', ch = '%c', count = %d\n", res, s, ch, pos);
  *s = ch = pos = 0;
  res = s21_sscanf("  abc de ", " %*2c%n%ls%*2s%lc", &pos, s, &ch);
  printf("s21  res = %d, s = '%ls', ch = '%c', count = %d\n", res, s, ch, pos);

  void* ptr = (void*)0xfff;
  pos = 0;
  res = sscanf("  -0xFF", "%4p%n", &ptr, &pos);
  printf("base res = %d, ptr = %p, pos = %d\n", res, ptr, pos);
  ptr = (void*)0xfff;
  pos = 0;
  res = s21_sscanf("  -0xFF", "%4p%n", &ptr, &pos);
  printf("s21  res = %d, ptr = %p, pos = %d\n", res, ptr, pos);

  float s21_val;
  res = s21_sscanf("1.23e-4", "%f", &s21_val);
  printf("res = %d, val = %f\n", res, s21_val);

  return 0;
}

void testing(int mode) {
  switch (mode) {
    case 1: {
      puts("=== Base sscanf with width ===");
      int x, res;
      char str[100] = {0};
      char* format[] = {"%1i%s", "%2i%s", "%3i%s", "%4i%s",
                        "%1x%s", "%2x%s", "%3x%s", "%4x%s"};
      char* src[] = {"0xFFabc", "-0xFFabc"};
      for (s21_size i = 0; i < sizeof(src) / sizeof(*src); i++) {
        for (s21_size j = 0; j < sizeof(format) / sizeof(*format); j++) {
          x = 100;
          s21_strncpy(str, "START", 10);
          res = sscanf(src[i], format[j], &x, str);
          printf("srs = '%s', format = '%s', res = %d, x = %d, str = '%s'\n",
                 src[i], format[j], res, x, str);
        }
      }
    } break;
    case 2: {
      puts("=== Compare sscanf and s21_sscanf with width INT ===");
      int x_base, y_base, x_s21, y_s21;
      int res_base, count_base, res_s21, count_s21;

      char* format[] = {"%1i%x%n", "%2i%x%n", "%3i%x%n", "%4i%x%n", "%5i%x%n",
                        "%1x%x%n", "%2x%x%n", "%3x%x%n", "%4x%x%n", "%5x%x%n",
                        "%1o%x%n", "%2o%x%n", "%3o%x%n", "%4o%x%n", "%5o%x%n"};
      char* src[] = {"0xFFabc", "-0xFFabc"};
      for (s21_size i = 0; i < sizeof(src) / sizeof(*src); i++) {
        for (s21_size j = 0; j < sizeof(format) / sizeof(*format); j++) {
          x_base = y_base = count_base = x_s21 = y_s21 = count_s21 = 100;
          res_base = sscanf(src[i], format[j], &x_base, &y_base, &count_base);
          res_s21 = s21_sscanf(src[i], format[j], &x_s21, &y_s21, &count_s21);
          if (x_base != x_s21 || y_base != y_s21 || res_base != res_s21 ||
              count_base != count_s21) {
            printf("srs = '%s', format = '%s'\n", src[i], format[j]);
            printf(
                "res_base = %d, x_base = %d, y_base = %d, count_base = "
                "%d\n",
                res_base, x_base, y_base, count_base);
            printf(
                "res_s21  = %d, x_s21  = %d, y_s21  = %d, count_s21  = "
                "%d\n",
                res_s21, x_s21, y_s21, count_s21);
          }
        }
      }
    } break;
    case 3: {
      puts("=== Compare sscanf and s21_sscanf with width FLOAT ===");
      float x_base, y_base, x_s21, y_s21;
      int res_base, count_base, res_s21, count_s21;

      char* format[] = {"%1f%f%n", "%2f%f%n", "%3f%f%n", "%4f%f%n",
                        "%1f%f%n", "%2f%f%n", "%3f%f%n", "%4f%f%n",
                        "%1f%f%n", "%2f%f%n", "%3f%f%n", "%4f%f%n"};
      char* src[] = {"0xF0xFa.bc", "-0xF0xFa.bc"};
      for (s21_size i = 0; i < sizeof(src) / sizeof(*src); i++) {
        for (s21_size j = 0; j < sizeof(format) / sizeof(*format); j++) {
          x_base = y_base = count_base = x_s21 = y_s21 = count_s21 = 100;
          res_base = sscanf(src[i], format[j], &x_base, &y_base, &count_base);
          res_s21 = s21_sscanf(src[i], format[j], &x_s21, &y_s21, &count_s21);
          if (x_base != x_s21 || y_base != y_s21 || res_base != res_s21 ||
              count_base != count_s21) {
            printf("srs = '%s', format = '%s'\n", src[i], format[j]);
            printf(
                "res_base = %d, x_base = %.1f, y_base = %.1f, count_base = "
                "%d\n",
                res_base, x_base, y_base, count_base);
            printf(
                "res_s21  = %d, x_s21  = %.1f, y_s21  = %.1f, count_s21  = "
                "%d\n",
                res_s21, x_s21, y_s21, count_s21);
          }
        }
      }
    } break;
    default:
      break;
  }
}
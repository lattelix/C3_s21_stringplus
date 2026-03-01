#include <check.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"


START_TEST(test_sscanf_basic_success) {
    const char *input = "42 3.14 hello";
    int d;
    float f;
    char s[10];
    int result = s21_sscanf(input, "%d %f %s", &d, &f, s);
    ck_assert_int_eq(result, 3);
    ck_assert_int_eq(d, 42);
    ck_assert_float_eq(f, 3.14f);
    ck_assert_str_eq(s, "hello");
}
END_TEST


START_TEST(test_sscanf_partial_match) {
    const char *input = "42 abc";
    int d1, d2;
    int result = s21_sscanf(input, "%d %d", &d1, &d2);
    ck_assert_int_eq(result, 1);  
    ck_assert_int_eq(d1, 42);
}
END_TEST


START_TEST(test_sscanf_no_match) {
    const char *input = "abc";
    int d;
    int result = s21_sscanf(input, "%d", &d);
    ck_assert_int_eq(result, 0);
}
END_TEST


START_TEST(test_sscanf_empty_string) {
    const char *input = "";
    int d;
    int result = s21_sscanf(input, "%d", &d);
    ck_assert_int_eq(result, EOF);  
}
END_TEST


START_TEST(test_sscanf_d) {
    const char *input = "42 -17 0";
    int a, b, c;
    int result = s21_sscanf(input, "%d %d %d", &a, &b, &c);
    ck_assert_int_eq(result, 3);
    ck_assert_int_eq(a, 42);
    ck_assert_int_eq(b, -17);
    ck_assert_int_eq(c, 0);
}
END_TEST


START_TEST(test_sscanf_i) {
    const char *input = "42 052 0x2A";
    int dec, oct, hex;
    int result = s21_sscanf(input, "%i %i %i", &dec, &oct, &hex);
    ck_assert_int_eq(result, 3);
    ck_assert_int_eq(dec, 42);
    ck_assert_int_eq(oct, 042);      
    ck_assert_int_eq(hex, 0x2A);      
}
END_TEST


START_TEST(test_sscanf_o) {
    const char *input = "52 0";
    unsigned int a, b;
    int result = s21_sscanf(input, "%o %o", &a, &b);
    ck_assert_int_eq(result, 2);
    ck_assert_int_eq(a, 052);         
    ck_assert_int_eq(b, 0);
}
END_TEST


START_TEST(test_sscanf_x) {
    const char *input = "2A 0x2a ff";
    unsigned int a, b, c;
    int result = s21_sscanf(input, "%x %x %x", &a, &b, &c);
    ck_assert_int_eq(result, 3);
    ck_assert_int_eq(a, 0x2A);
    ck_assert_int_eq(b, 0x2A);
    ck_assert_int_eq(c, 0xFF);
}
END_TEST

START_TEST(test_sscanf_f) {
    const char *input = "3.14 -2.5 1e3";
    float a, b, c;
    int result = s21_sscanf(input, "%f %f %f", &a, &b, &c);
    ck_assert_int_eq(result, 3);
    ck_assert_float_eq(a, 3.14f);
    ck_assert_float_eq(b, -2.5f);
    ck_assert_float_eq(c, 1000.0f);
}
END_TEST


START_TEST(test_sscanf_special_floats) {
    const char *input = "inf -inf nan";
    float a, b, c;
    int result = s21_sscanf(input, "%f %f %f", &a, &b, &c);
    ck_assert_int_eq(result, 3);
    
    
}
END_TEST

START_TEST(test_sscanf_s) {
    const char *input = "hello world";
    char s1[10], s2[10];
    int result = s21_sscanf(input, "%s %s", s1, s2);
    ck_assert_int_eq(result, 2);
    ck_assert_str_eq(s1, "hello");
    ck_assert_str_eq(s2, "world");
}
END_TEST


START_TEST(test_sscanf_s_width) {
    const char *input = "hello_world";
    char s[6];
    int result = s21_sscanf(input, "%5s", s);
    ck_assert_int_eq(result, 1);
    ck_assert_str_eq(s, "hello");
}
END_TEST


START_TEST(test_sscanf_c) {
    const char *input = "a";
    char c;
    int result = s21_sscanf(input, "%c", &c);
    ck_assert_int_eq(result, 1);
    ck_assert_int_eq(c, 'a');
}
END_TEST


START_TEST(test_sscanf_c_multiple) {
    const char *input = "abc";
    char a, b, c;
    int result = s21_sscanf(input, "%c%c%c", &a, &b, &c);
    ck_assert_int_eq(result, 3);
    ck_assert_int_eq(a, 'a');
    ck_assert_int_eq(b, 'b');
    ck_assert_int_eq(c, 'c');
}
END_TEST


START_TEST(test_sscanf_c_width) {
    const char *input = "abc";
    char buf[4] = {0};
    int result = s21_sscanf(input, "%3c", buf);
    ck_assert_int_eq(result, 1);
    ck_assert_mem_eq(buf, "abc", 3);  
}
END_TEST

START_TEST(test_sscanf_suppress) {
    const char *input = "42 hello 3.14";
    int d;
    float f;
    int result = s21_sscanf(input, "%d %*s %f", &d, &f);
    ck_assert_int_eq(result, 2);  
    ck_assert_int_eq(d, 42);
    ck_assert_float_eq(f, 3.14f);
}
END_TEST


START_TEST(test_sscanf_hd) {
    const char *input = "32767";
    short s;
    int result = s21_sscanf(input, "%hd", &s);
    ck_assert_int_eq(result, 1);
    ck_assert_int_eq(s, 32767);
}
END_TEST


START_TEST(test_sscanf_ld) {
    const char *input = "1234567890";
    long l;
    int result = s21_sscanf(input, "%ld", &l);
    ck_assert_int_eq(result, 1);
    ck_assert_int_eq(l, 1234567890L);
}
END_TEST


START_TEST(test_sscanf_lf) {
    const char *input = "3.1415926535";
    double d;
    int result = s21_sscanf(input, "%lf", &d);
    ck_assert_int_eq(result, 1);
    ck_assert_double_eq(d, 3.1415926535);
}
END_TEST


START_TEST(test_sscanf_flag_plus) {
    const char *input = "+42";
    int d;
    int result = s21_sscanf(input, "%+d", &d);  
    ck_assert_int_eq(result, 1);
    ck_assert_int_eq(d, 42);
}
END_TEST


START_TEST(test_sscanf_width) {
    const char *input = "123456";
    int a, b;
    int result = s21_sscanf(input, "%2d%3d", &a, &b);
    ck_assert_int_eq(result, 2);
    ck_assert_int_eq(a, 12);
    ck_assert_int_eq(b, 345);
}
END_TEST


START_TEST(test_sscanf_n) {
    const char *input = "hello 42";
    int n1, n2;
    char s[10];
    int d;
    int result = s21_sscanf(input, "%s%n %d%n", s, &n1, &d, &n2);
    ck_assert_int_eq(result, 2);  
    ck_assert_int_eq(n1, 5);
    ck_assert_int_eq(n2, 8);
}
END_TEST


START_TEST(test_sscanf_p) {
    const char *input = "0x7fff12345678";
    void *p;
    int result = s21_sscanf(input, "%p", &p);
    ck_assert_int_eq(result, 1);
    
    ck_assert_ptr_nonnull(p);
}
END_TEST

START_TEST(test_sscanf_whitespace) {
    const char *input = "  \t 42  \n  3.14  ";
    int d;
    float f;
    int result = s21_sscanf(input, "%d %f", &d, &f);
    ck_assert_int_eq(result, 2);
    ck_assert_int_eq(d, 42);
    ck_assert_float_eq(f, 3.14f);
}
END_TEST

START_TEST(test_sscanf_literal_whitespace) {
    const char *input = "hello world";
    char s1[10], s2[10];
    int result = s21_sscanf(input, "hello world", s1, s2); 
    
    ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_sscanf_overflow) {
    const char *input = "30000";
    short s;
    int result = s21_sscanf(input, "%hd", &s);
    
    
    ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_sscanf_buffer_overflow_protection) {
    const char *input = "verylongstring";
    char buf[5];
    int result = s21_sscanf(input, "%4s", buf);
    ck_assert_int_eq(result, 1);
    ck_assert_str_eq(buf, "very");
}
END_TEST


START_TEST(test_sscanf_u) {
    const char *input = "42 0 4294967295";
    unsigned int a, b, c;
    int result = s21_sscanf(input, "%u %u %u", &a, &b, &c);
    ck_assert_int_eq(result, 3);
    ck_assert_int_eq(a, 42u);
    ck_assert_int_eq(b, 0u);
    ck_assert_int_eq(c, 4294967295u);
}
END_TEST


START_TEST(test_sscanf_percent) {
    const char *input = "%";
    char c;
    int result = s21_sscanf(input, "%%%c", &c); 
    ck_assert_int_eq(result, 0); 
    
    result = s21_sscanf(input, "%%");
    ck_assert_int_eq(result, 0); 
}
END_TEST


START_TEST(test_sscanf_e) {
    const char *input = "6.02e23 1.0E-10 1e3";
    float a, b, c;
    int result = s21_sscanf(input, "%e %E %g", &a, &b, &c);
    ck_assert_int_eq(result, 3);
    ck_assert_float_eq(a, 6.02e23f);
    ck_assert_float_eq(b, 1.0e-10f);
    ck_assert_float_eq(c, 1000.0f);
}
END_TEST


START_TEST(test_sscanf_float_width) {
    const char *input = "123.456";
    float f;
    int result = s21_sscanf(input, "%4f", &f);
    ck_assert_int_eq(result, 1);
    ck_assert_float_eq(f, 123.4f); 
}
END_TEST


START_TEST(test_sscanf_float_precision) {
    const char *input = "3.14159";
    float f;
    int result = s21_sscanf(input, "%.2f", &f); 
    
    
    ck_assert_int_eq(result, 1);
    ck_assert_float_eq(f, 3.14159f);
}
END_TEST


START_TEST(test_sscanf_Lf) {
    const char *input = "3.14159265358979323846";
    long double ld;
    int result = s21_sscanf(input, "%Lf", &ld);
    ck_assert_int_eq(result, 1);
    
    long double std_ld;
    sscanf(input, "%Lf", &std_ld);
    ck_assert(ld == std_ld); 
}
END_TEST

Suite *suite_s21_sscanf(void) {
  Suite *s = suite_create("s21_sscanf");
  TCase *tc = tcase_create("Core");
    // Базовые
    tcase_add_test(tc, test_sscanf_basic_success);
    tcase_add_test(tc, test_sscanf_partial_match);
    tcase_add_test(tc, test_sscanf_no_match);
    tcase_add_test(tc, test_sscanf_empty_string);

    // Целые
    tcase_add_test(tc, test_sscanf_d);
    tcase_add_test(tc, test_sscanf_i);
    tcase_add_test(tc, test_sscanf_o);
    tcase_add_test(tc, test_sscanf_u);
    tcase_add_test(tc, test_sscanf_x);
    tcase_add_test(tc, test_sscanf_overflow);


    // Плавающие
    tcase_add_test(tc, test_sscanf_f);
    tcase_add_test(tc, test_sscanf_e);
    tcase_add_test(tc, test_sscanf_special_floats);
    tcase_add_test(tc, test_sscanf_float_precision);

    // Строки и символы
    tcase_add_test(tc, test_sscanf_s);
    tcase_add_test(tc, test_sscanf_s_width);
    tcase_add_test(tc, test_sscanf_c);
    tcase_add_test(tc, test_sscanf_c_multiple);
    tcase_add_test(tc, test_sscanf_c_width);

    // Подавление
    tcase_add_test(tc, test_sscanf_suppress);

    // Модификаторы размера
    tcase_add_test(tc, test_sscanf_hd);
    tcase_add_test(tc, test_sscanf_ld);
    tcase_add_test(tc, test_sscanf_lf);
    tcase_add_test(tc, test_sscanf_Lf);

    // Ширина
    tcase_add_test(tc, test_sscanf_width);
    tcase_add_test(tc, test_sscanf_float_width);

    // Специальные
    tcase_add_test(tc, test_sscanf_n);
    tcase_add_test(tc, test_sscanf_p);
    tcase_add_test(tc, test_sscanf_percent);
    tcase_add_test(tc, test_sscanf_flag_plus);

    // Пробелы
    tcase_add_test(tc, test_sscanf_whitespace);
    tcase_add_test(tc, test_sscanf_literal_whitespace);

    // Краевые
    tcase_add_test(tc, test_sscanf_buffer_overflow_protection);


  suite_add_tcase(s, tc);
  return s;
}
#include <stdio.h>
#include <string.h>

#include "../s21_string.h"

#define SIZE 5
#define MY_NULL ((void*)0)

typedef unsigned long my_size_t;
typedef unsigned char byte;

void* my_memchr(const void*, int, my_size_t);

int main(void) {
  printf("===== testing =====\n");
  char* str = "hello";
  int c = 'l';
  int n = 7;

  printf("str        = %p\n", str);
  printf("memchr     = %p\n", memchr(str, c, n));
  printf("my_memchr  = %p\n", my_memchr(str, c, n));
  printf("s21_memchr = %p\n", s21_memchr(str, c, n));

  return 0;
}

void* my_memchr(const void* src, int c, my_size_t n) {
  void* result = MY_NULL;
  const byte* ptr = src;
  byte value = (byte)c;

  for (my_size_t i = 0; !result && i < n; ++i) {
    if (ptr[i] == value) result = (void*)&ptr[i];
  }
  return result;
}
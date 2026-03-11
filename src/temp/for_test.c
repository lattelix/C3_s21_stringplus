#include <stdarg.h>
#include <stdio.h>
// #include <string.h>
// #include <wchar.h>

#include "../s21_string.h"

typedef struct {
  const char* s;
  int count, stop;
  int spec;
  va_list args;
} Parser_state;

int s21_sscanf(const char* str, const char* format, ...);
int is_space(char c);
int is_digit(char c);
int parse_number(Parser_state* state);

int main(void) {
  puts("=== Testing ===");
  char* str = "%d  \v-0xff 456";
  char* format = "%%d\t%x  %d%";
  // char* format = "%d%d";
  int a = 100, b = 200;
  int res = s21_sscanf(str, format, &a, &b);
  printf("res = %d, a = %u, b = %d\n", res, a, b);

  // char c = 'a';
  // res = sscanf(" ", "%c", &c);
  // printf("res = %d, c = |%c|\n", res, c);
  char* str_hex = "-0xff";
  int hex = 10000;
  res = sscanf(str_hex, "%X", &hex);
  printf("res = %d, hex = %u\n", res, hex);

  return 0;
}

int s21_sscanf(const char* str, const char* format, ...) {
  Parser_state state = {.s = str, .count = 0, .stop = 0};
  va_start(state.args, format);

  for (int i = 0; !state.stop && format[i] != '\0'; ++i) {
    if (format[i] == '%' && format[i + 1] != '\0') {
      i++;
      if (format[i] == '%') {
        if (*state.s != format[i]) state.stop = 1;
        state.s++;
      } else if (s21_strchr("diouxX", format[i]) != S21_NULL) {
        state.spec = format[i];
        if (parse_number(&state))
          state.count++;
        else
          state.stop = 1;
      }
    } else if (is_space(format[i])) {
      while (is_space(*state.s)) state.s++;
    } else {
      if (*state.s != format[i]) state.stop = 1;
      state.s++;
    }

    if (*state.s == '\0') state.stop = 1;
  }
  va_end(state.args);
  return state.count;
}

int is_space(char c) { return (c == ' ') || (c >= '\t' && c <= '\r'); }
int hex_to_digit(char c) {
  int digit = 16;
  if (c >= '0' && c <= '9')
    digit = c - '0';
  else if (c >= 'a' && c <= 'f')
    digit = c - 'a' + 10;
  else if (c >= 'A' && c <= 'F')
    digit = c - 'A' + 10;
  return digit;
}

int parse_number(Parser_state* state) {
  while (is_space(*state->s)) state->s++;

  int sign = 1;
  if (*state->s == '-' || *state->s == '+') {
    sign = (*state->s == '-') ? -1 : 1;
    state->s++;
  }

  int base = 10;
  if (state->spec == 'i' && *state->s == '0') {
    state->s++;
    if (*state->s == 'x' || *state->s == 'X') {
      state->s++;
      base = 16;
    } else {
      base = 8;
    }
  }
  if (state->spec == 'x' || state->spec == 'X') {
    base = 16;
    if (*state->s == '0' &&
        (*(state->s + 1) == 'x' || *(state->s + 1) == 'X')) {
      state->s += 2;
    }
  }
  if (state->spec == 'o') base = 8;

  unsigned long long value = 0;
  int success = 0, digit = 0;
  while ((digit = hex_to_digit(*state->s)) < base) {
    success = 1;
    value = value * base + digit;
    state->s++;
  }

  if (success) {
    if (state->spec == 'o' || state->spec == 'u' || state->spec == 'x' ||
        state->spec == 'X') {
      unsigned int* ptr = va_arg(state->args, unsigned int*);
      *ptr = sign * value;
    } else {
      int* ptr = va_arg(state->args, int*);
      *ptr = sign * value;
    }
  }
  return success;
}
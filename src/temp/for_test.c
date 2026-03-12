#include <math.h>
#include <stdarg.h>
#include <stdio.h>
// #include <string.h>
// #include <wchar.h>

#include "../s21_string.h"

typedef struct {
  const char* s;
  int count;
  int stop;
  int spec;
  int length_mod;
  va_list args;
} Parser_state;

int s21_sscanf(const char* str, const char* format, ...);
int is_space(char c);
int hex_to_digit(char c);
int check_sign(Parser_state* state);
int check_base(Parser_state* state);
int parse_number(Parser_state* state);
int parse_float(Parser_state* state);

int main(void) {
  puts("=== Testing ===");
  char ch;
  int res = sscanf("abc", "%3c", &ch);
  printf("ch = |%3c|, res = %d\n", ch, res);
  return 0;
}

int s21_sscanf(const char* str, const char* format, ...) {
  Parser_state state = {.s = str};
  va_start(state.args, format);

  for (int i = 0; !state.stop && format[i] != '\0'; ++i) {
    // printf("format[%d] = |%c|\n", i, format[i]);
    if (format[i] == '%' && format[i + 1] == '%') {
      i++;
      if (*state.s != '%') state.stop = 1;
      state.s++;
    } else if (format[i] == '%') {
      i++;
      if (format[i] == 'h' || format[i] == 'l' || format[i] == 'L') {
        state.length_mod = format[i++];
      }
      if (format[i] != '\0' && s21_strchr("diouxX", format[i]) != S21_NULL) {
        state.spec = format[i];
        if (parse_number(&state))
          state.count++;
        else
          state.stop = 1;
      }
      if (format[i] != '\0' && s21_strchr("eEfgG", format[i]) != S21_NULL) {
        state.spec = format[i];
        if (parse_float(&state))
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

    if (*state.s == '\0') {
      state.stop = 1;
      if (state.count == 0) state.count = -1;
    }
    if (format[i] == '\0') state.stop = 1;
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
int check_sign(Parser_state* state) {
  int sign = 1;
  if (*state->s == '-' || *state->s == '+') {
    sign = (*state->s == '-') ? -1 : 1;
    state->s++;
  }
  return sign;
}
int check_base(Parser_state* state) {
  int base = 10;
  if (state->spec == 'i' && *state->s == '0') {
    state->s++;
    if (*state->s == 'x' || *state->s == 'X') {
      state->s++;
      base = 16;
    } else {
      base = 8;
    }
  } else if (state->spec == 'x' || state->spec == 'X') {
    base = 16;
    if (*state->s == '0' &&
        (*(state->s + 1) == 'x' || *(state->s + 1) == 'X')) {
      state->s += 2;
    }
  } else if (state->spec == 'o') {
    base = 8;
  } else if (*state->s == '0' &&
             (*(state->s + 1) == 'x' || *(state->s + 1) == 'X')) {
    base = 16;
    state->s += 2;
  }

  return base;
};

int parse_number(Parser_state* state) {
  while (is_space(*state->s)) state->s++;

  int sign = check_sign(state);
  int base = check_base(state);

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
      if (state->length_mod == 'h') {
        unsigned short* ptr = va_arg(state->args, unsigned short*);
        *ptr = sign * value;
      } else if (state->length_mod == 'l') {
        unsigned long* ptr = va_arg(state->args, unsigned long*);
        *ptr = sign * value;
      } else {
        unsigned int* ptr = va_arg(state->args, unsigned int*);
        *ptr = sign * value;
      }
    } else {
      if (state->length_mod == 'h') {
        short* ptr = va_arg(state->args, short*);
        *ptr = sign * value;
      } else if (state->length_mod == 'l') {
        long* ptr = va_arg(state->args, long*);
        *ptr = sign * value;
      } else {
        int* ptr = va_arg(state->args, int*);
        *ptr = sign * value;
      }
    }
  }
  return success;
}

int parse_float(Parser_state* state) {
  while (is_space(*state->s)) state->s++;

  int sign = check_sign(state);
  int base = check_base(state);

  long double value = 0.0, digit = 0.0;
  int success = 0;
  while ((digit = hex_to_digit(*state->s)) < base) {
    success = 1;
    value = value * base + digit;
    state->s++;
  }

  if (*state->s == '.') {
    state->s++;
    long double fraction = 0.0, divider = 1.0;
    while ((digit = hex_to_digit(*state->s)) < base) {
      success = 1;
      fraction = fraction * base + digit;
      divider *= base;
      state->s++;
    }
    value += fraction / divider;
  }

  if (success) {
    if ((base == 16 && (*state->s == 'p' || *state->s == 'P')) ||
        (*state->s == 'e' || *state->s == 'E')) {
      state->s++;
      int exp_sign = check_sign(state);
      long long int exp = 0;
      while ((digit = hex_to_digit(*state->s)) < 10) {
        exp = exp * 10 + digit;
        state->s++;
      }
      if (base == 16)
        value *= pow(2, exp_sign * exp);
      else
        value *= pow(10, exp_sign * exp);
    }
    if (state->length_mod == 'L') {
      long double* ptr = va_arg(state->args, long double*);
      *ptr = sign * value;
    } else if (state->length_mod == 'l') {
      double* ptr = va_arg(state->args, double*);
      *ptr = sign * value;
    } else {
      float* ptr = va_arg(state->args, float*);
      *ptr = sign * value;
    }
  }
  return success;
}
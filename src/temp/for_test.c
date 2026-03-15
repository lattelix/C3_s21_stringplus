#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
// #include <string.h>
#include <wchar.h>

#include "../s21_string.h"

typedef struct {
  const char* s;
  const char* const start;
  const char* f;
  char* buffer;
  const char* lim_s;
  int count;
  int stop;
  int spec;
  int length_mod;
  int width;
  int suppress;
  int is_EOF;
  va_list args;
} Parser_state;

int s21_sscanf(const char* str, const char* format, ...);
void testing(int mode);
// static int _is_space(char c);
// static int _hex_to_digit(char c);
// static int _check_sign(Parser_state* state);
// static int _check_base(Parser_state* state, int* status);
// static void _check_width(Parser_state* state);
// static void _record_int(Parser_state* state, unsigned long* value, int*
// sign); static void _record_float(Parser_state* state, long double* value);
// static int _initial_setup(Parser_state* state);
// static void _parse_int(Parser_state* state);
// static void _parse_float(Parser_state* state);
// static void _parse_char(Parser_state* state);
// static void _parse_str(Parser_state* state);
// static void _parse_count(Parser_state* state);
// static void _call_parser(Parser_state* state);

int main(void) {
  puts("=== Start ===");
  testing(2);
  testing(3);
  int pos = 100;
  char s[20] = {0}, ch = 0;
  int res = sscanf("  abc de ", " %*2c%n%s%*2s%c", &pos, s, &ch);
  printf("base res = %d, s = '%s', ch = '%c', count = %d\n", res, s, ch, pos);
  *s = ch = pos = 0;
  res = s21_sscanf("  abc de ", " %*2c%n%s%*2s%c", &pos, s, &ch);
  printf("s21  res = %d, s = '%s', ch = '%c', count = %d\n", res, s, ch, pos);

  void* ptr = (void*)0xfff;
  pos = 0;
  res = sscanf("  -0xFF", "%4p%n", &ptr, &pos);
  printf("base res = %d, ptr = %p, pos = %d\n", res, ptr, pos);
  ptr = (void*)0xfff;
  pos = 0;
  res = s21_sscanf("  -0xFF", "%4p%n", &ptr, &pos);
  printf("s21  res = %d, ptr = %p, pos = %d\n", res, ptr, pos);
  return 0;
}

static int _is_space(char c) { return (c == ' ') || (c >= '\t' && c <= '\r'); }

static int _hex_to_digit(char c) {
  int digit = 16;
  if (c >= '0' && c <= '9')
    digit = c - '0';
  else if (c >= 'a' && c <= 'f')
    digit = c - 'a' + 10;
  else if (c >= 'A' && c <= 'F')
    digit = c - 'A' + 10;
  return digit;
}

static int _check_sign(Parser_state* state) {
  int sign = 1;
  if (*state->lim_s == '-' || *state->lim_s == '+') {
    sign = (*state->lim_s == '-') ? -1 : 1;
    state->lim_s++;
  }
  return sign;
}

static int _check_base(Parser_state* state, int* status) {
  int base = 10;
  if (state->spec == 'i') {
    if (*state->lim_s == '0' &&
        (*(state->lim_s + 1) == 'x' || *(state->lim_s + 1) == 'X')) {
      base = 16;
      state->lim_s += 2;
      *status = 1;
    } else if (*state->lim_s == '0') {
      base = 8;
      state->lim_s++;
      *status = 1;
    }

  } else if (state->spec == 'x' || state->spec == 'X' || state->spec == 'p') {
    base = 16;
    if (*state->lim_s == '0' &&
        (*(state->lim_s + 1) == 'x' || *(state->lim_s + 1) == 'X')) {
      state->lim_s += 2;
      *status = 1;
    }

  } else if (state->spec == 'o') {
    base = 8;

  } else if (s21_strchr("eEfgG", state->spec) != S21_NULL) {
    if (*state->lim_s == '0' &&
        (*(state->lim_s + 1) == 'x' || *(state->lim_s + 1) == 'X')) {
      base = 16;
      state->lim_s += 2;
      *status = 1;
    }
  }

  return base;
};

static void _check_width(Parser_state* state) {
  int width = 0, digit = 0;
  while ((digit = _hex_to_digit(*state->f)) < 10) {
    width = width * 10 + digit;
    state->f++;
  }
  state->width = width;
}

static void _record_int(Parser_state* state, unsigned long* value, int* sign) {
  if (state->spec == 'o' || state->spec == 'u' || state->spec == 'x' ||
      state->spec == 'X') {
    if (state->length_mod == 'h') {
      unsigned short* ptr = va_arg(state->args, unsigned short*);
      *ptr = *sign * *value;
    } else if (state->length_mod == 'l') {
      unsigned long* ptr = va_arg(state->args, unsigned long*);
      *ptr = *sign * *value;
    } else {
      unsigned int* ptr = va_arg(state->args, unsigned int*);
      *ptr = *sign * *value;
    }
  } else if (state->spec == 'd' || state->spec == 'i') {
    if (state->length_mod == 'h') {
      short* ptr = va_arg(state->args, short*);
      *ptr = *sign * *value;
    } else if (state->length_mod == 'l') {
      long* ptr = va_arg(state->args, long*);
      *ptr = *sign * *value;
    } else {
      int* ptr = va_arg(state->args, int*);
      *ptr = *sign * *value;
    }
  } else if (state->spec == 'p') {
    void** ptr = va_arg(state->args, void**);
    *ptr = (void*)(*sign * *value);
  }
}

static void _record_float(Parser_state* state, long double* value) {
  if (state->length_mod == 'L') {
    long double* ptr = va_arg(state->args, long double*);
    *ptr = *value;
  } else if (state->length_mod == 'l') {
    double* ptr = va_arg(state->args, double*);
    *ptr = *value;
  } else {
    float* ptr = va_arg(state->args, float*);
    *ptr = *value;
  }
}

static int _initial_setup(Parser_state* state) {
  if (state->spec != 'c') {
    while (_is_space(*state->s)) state->s++;
  }

  int len = s21_strlen(state->s);
  if (len == 0) {
    state->stop = 1;
    if (state->count == 0) state->is_EOF = 1;
  } else {
    if (state->spec == 'c' && state->width == 0) {
      state->width = 1;
    } else if (state->width == 0 || state->width > len) {
      state->width = len;
    }

    state->lim_s = s21_strncpy(state->buffer, state->s, state->width);
    state->buffer[state->width] = '\0';
  }

  return len;
}

static void _parse_int(Parser_state* state) {
  if (!_initial_setup(state)) return;
  unsigned long value = 0;
  int success = 0, digit = 0;
  int sign = _check_sign(state);
  int base = _check_base(state, &success);

  while ((digit = _hex_to_digit(*state->lim_s)) < base) {
    success = 1;
    value = value * base + digit;
    state->lim_s++;
  }

  if (success) {
    if (!state->suppress) {
      _record_int(state, &value, &sign);
      state->count++;
    }
    state->s += state->lim_s - state->buffer;
  } else {
    state->stop = 1;
  }
}

static void _parse_float(Parser_state* state) {
  if (!_initial_setup(state)) return;
  long double value = 0.0, digit = 0.0;
  int success = 0;
  int sign = _check_sign(state);
  int base = _check_base(state, &success);

  while ((digit = _hex_to_digit(*state->lim_s)) < base) {
    success = 1;
    value = value * base + digit;
    state->lim_s++;
  }

  if (*state->lim_s == '.') {
    state->lim_s++;
    long double fraction = 0.0, divider = 1.0;
    while ((digit = _hex_to_digit(*state->lim_s)) < base) {
      success = 1;
      fraction = fraction * base + digit;
      divider *= base;
      state->lim_s++;
    }
    value += fraction / divider;
  }

  if (success) {
    if ((base == 16 && (*state->lim_s == 'p' || *state->lim_s == 'P')) ||
        (*state->lim_s == 'e' || *state->lim_s == 'E')) {
      state->lim_s++;
      int exp_sign = _check_sign(state);
      unsigned long exp = 0;
      while ((digit = _hex_to_digit(*state->lim_s)) < 10) {
        exp = exp * 10 + digit;
        state->lim_s++;
      }
      if (base == 16)
        value *= pow(2, exp_sign * exp);
      else
        value *= pow(10, exp_sign * exp);
    }
    if (!state->suppress) {
      value *= sign;
      _record_float(state, &value);
      state->count++;
    }
    state->s += state->lim_s - state->buffer;
  } else {
    state->stop = 1;
  }
}

static void _parse_char(Parser_state* state) {
  if (!_initial_setup(state)) return;
  if (!state->suppress) {
    if (state->length_mod == 'l') {
      wchar_t* ptr = va_arg(state->args, wchar_t*);
      while (*state->lim_s != '\0') {
        *ptr++ = *state->lim_s++;
      }
    } else {
      char* ptr = va_arg(state->args, char*);
      while (*state->lim_s != '\0') {
        *ptr++ = *state->lim_s++;
      }
    }
    state->count++;
  }
  state->s += state->width;
}

static void _parse_str(Parser_state* state) {
  if (!_initial_setup(state)) return;
  if (!state->suppress) {
    if (state->length_mod == 'l') {
      wchar_t* ptr = va_arg(state->args, wchar_t*);
      while (*state->lim_s != '\0' && !_is_space(*state->lim_s)) {
        *ptr++ = *state->lim_s++;
      }
      *ptr = L'\0';
    } else {
      char* ptr = va_arg(state->args, char*);
      while (*state->lim_s != '\0' && !_is_space(*state->lim_s)) {
        *ptr++ = *state->lim_s++;
      }
      *ptr = '\0';
    }
    state->count++;
  } else {
    while (*state->lim_s != '\0' && !_is_space(*state->lim_s)) {
      state->lim_s++;
    }
  }
  state->s += state->lim_s - state->buffer;
}

static void _parse_count(Parser_state* state) {
  int* ptr = va_arg(state->args, int*);
  *ptr = state->s - state->start;
}

static void _call_parser(Parser_state* state) {
  switch (state->spec) {
    case 'd':
    case 'i':
    case 'o':
    case 'u':
    case 'x':
    case 'X':
    case 'p':
      _parse_int(state);
      break;
    case 'e':
    case 'E':
    case 'f':
    case 'g':
    case 'G':
      _parse_float(state);
      break;
    case 'c':
      _parse_char(state);
      break;
    case 's':
      _parse_str(state);
      break;
    case 'n':
      _parse_count(state);
      break;
    default:
      fprintf(stderr, "unknown conversion type character ‘%c’ in format\n",
              state->spec);
      state->stop = 1;
      break;
  }
}

int s21_sscanf(const char* str, const char* format, ...) {
  Parser_state state = {.s = str, .start = str, .f = format};
  state.buffer = calloc(s21_strlen(str) + 1, sizeof(char));
  if (state.buffer == S21_NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    return -1;
  }

  va_start(state.args, format);
  for (; !state.stop && *state.f != '\0'; state.f++) {
    state.suppress = state.length_mod = state.spec = 0;
    if (*state.f == '%' && *(state.f + 1) == '%') {
      state.f++;
      if (*state.s != '%') state.stop = 1;
      state.s++;
    } else if (*state.f == '%') {
      state.f++;
      if (*state.f == '*') {
        state.f++;
        state.suppress = 1;
      }
      _check_width(&state);
      if (*state.f == 'h' || *state.f == 'l' || *state.f == 'L') {
        state.length_mod = *state.f++;
      }
      state.spec = *state.f;
      _call_parser(&state);
    } else if (_is_space(*state.f)) {
      while (_is_space(*state.s)) state.s++;
    } else {
      if (*state.s != *state.f) state.stop = 1;
      state.s++;
    }
  }

  if (state.count == 0 && state.is_EOF == 1) state.count = -1;
  va_end(state.args);
  free(state.buffer);
  return state.count;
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
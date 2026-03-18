#include "s21_string.h"

#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void *s21_memchr(const void *str, int c, s21_size n) {
  void *result = S21_NULL;
  const byte *ptr = str;
  for (s21_size i = 0; i < n && !result; i++)
    if (ptr[i] == (byte)c)
      result = (void *)&ptr[i];
  return result;
}

int s21_memcmp(const void *str1, const void *str2, s21_size n) {
  int result = 0;
  for (s21_size i = 0; i < n && !result; i++) {
    result = ((char *)str1)[i] - ((char *)str2)[i];
  }
  return result;
}

void *s21_memcpy(void *dest, const void *src, s21_size n) {
  for (s21_size i = 0; i < n; i++)
    ((byte *)dest)[i] = ((byte *)src)[i];
  return dest;
}

void *s21_memset(void *str, int c, s21_size n) {
  for (s21_size i = 0; i < n; i++)
    ((byte *)str)[i] = (byte)c;
  return str;
}

char *s21_strncat(char *dest, const char *src, s21_size n) {
  char *inner = dest + s21_strlen(dest);
  for (s21_size i = 0; i < n && *(src + i); i++)
    *(inner++) = *(src + i);
  *(++inner) = '\0';
  return dest;
}

void s21_strcat(char *dest, const char *src) {
  while (*dest)
    dest++;
  while ((*dest++ = *src++))
    ;
}

char *s21_strchr(const char *str, int c) {
  int pos = -1;
  for (s21_size i = 0; i < s21_strlen(str) + 1 && (pos == -1); i++)
    if (str[i] == (signed char)c)
      pos = i;
  return pos == -1 ? S21_NULL
                   : (char *)str +
                         pos; // TODO преобразование решает проблему от gcc -
                              // warning: return discards ‘const’ qualifier from
                              // pointer target type [-Wdiscarded-qualifiers]
}

int s21_strncmp(const char *str1, const char *str2, s21_size n) {
  int result = 0;
  for (s21_size i = 0; i < n && (str1[i] || str2[i]) && !result;
       i++) { //(str1[i] || str2[i]) для случая где оба в одно время \0
    result = (byte)str1[i] - (byte)str2[i];
  }
  return result;
}

char *s21_strncpy(char *dest, const char *src, s21_size n) {
  s21_size src_len = s21_strlen(src);
  for (s21_size i = 0; i < n; i++) {
    if (i <= src_len)
      dest[i] = src[i];
    else
      dest[i] = '\0';
  }
  return dest;
}

s21_size s21_strcspn(const char *str1, const char *str2) {
  byte inner_array[256] = {0};
  s21_size result = 0;
  for (s21_size i = 0; i < s21_strlen(str2); i++)
    inner_array[(byte)str2[i]] = 1;
  for (s21_size i = 0; i < s21_strlen(str1); i++) {
    if (!inner_array[(byte)str1[i]])
      result++;
    else
      break;
  }
  return result;
}

// char *strerror(int errnum){ //TODO тут пока ничего не понятно
//   char* result;
//   return result;
// }

s21_size s21_strlen(const char *str) {
  s21_size result = 0;
  while (*(str++))
    result++;
  return result;
}

void *s21_to_upper(const char *str) {
  char *result;
  if (str) {
    s21_size len = s21_strlen(str);
    result = calloc(len + 1, sizeof(byte));
    for (s21_size i = 0; i < len; i++) {
      if (str[i] >= 'a' && str[i] <= 'z')
        result[i] = str[i] - ('a' - 'A');
      else
        result[i] = str[i];
    }
  }
  return str ? (void *)result : S21_NULL;
}

void *s21_to_lower(const char *str) {
  char *result;
  if (str) {
    s21_size len = s21_strlen(str);
    result = calloc(len + 1, sizeof(byte));
    for (s21_size i = 0; i < len; i++) {
      if (str[i] >= 'A' && str[i] <= 'Z')
        result[i] = str[i] + ('a' - 'A');
      else
        result[i] = str[i];
    }
  }
  return str ? (void *)result : S21_NULL;
}

void *s21_insert(const char *src, const char *str, s21_size start_index) {
  char *result = NULL;
  if (src && str && start_index < s21_strlen(src) + 1) {
    s21_size insertion_length = s21_strlen(str);
    s21_size total_size = s21_strlen(src) + insertion_length;
    result = calloc(total_size, sizeof(byte));
    for (s21_size i = 0; i < total_size; i++) {
      if (i >= start_index && i < start_index + insertion_length)
        result[i] = str[i - start_index];
      else if (i < start_index)
        result[i] = src[i];
      else
        result[i] = src[i - insertion_length];
    }
  }
  return (void *)result;
}

void *s21_trim(const char *src, const char *trim_chars) {
  char *result = S21_NULL;
  if (src && trim_chars) {
    byte symbols[256] = {0};
    s21_size len = s21_strlen(src);
    for (s21_size i = 0; i < s21_strlen(trim_chars); i++)
      symbols[(byte)trim_chars[i]] = 1;
    s21_size start_pos = 0;
    for (s21_size i = 0; i < len; i++)
      if (symbols[(byte)src[i]])
        start_pos++;
      else
        break;
    s21_size end_skip = 0;
    for (s21_size i = start_pos; i < len; i++)
      if (symbols[(byte)src[i]])
        end_skip++;
      else
        end_skip = 0;
    result = calloc(len + 1 - start_pos - end_skip, sizeof(byte));
    s21_strncpy(result, src + start_pos, len - start_pos - end_skip);
  };
  return result;
}

void s21_memmove(char *dest, const char *src, s21_size n) {
  if (dest < src) {
    for (s21_size i = 0; i < n; i++)
      dest[i] = src[i];
  } else {
    for (s21_size i = n; i > 0; i--)
      dest[i - 1] = src[i - 1];
  }
}

typedef struct {
  int flag_minus;
  int flag_plus;
  int flag_space;
  int flag_zero;
  int flag_hash;

  int width;
  int precision;
  int precision_specified;

  char length;
  char spec;
} _format_t;

static int _is_digit(char c) { return c >= '0' && c <= '9'; }

static void _reverse(char *str) {
  int i = 0, j = s21_strlen(str) - 1;
  while (i < j) {
    char tmp = str[i];
    str[i++] = str[j];
    str[j--] = tmp;
  }
}

static void _utoa_base(uint64_t value, int base, char *buf, int upper) {
  int i = 0;
  if (value == 0) {
    buf[i++] = '0';
  } else {
    while (value) {
      int digit = value % base;
      if (digit < 10)
        buf[i++] = '0' + digit;
      else
        buf[i++] = (upper ? 'A' : 'a') + digit - 10;
      value /= base;
    }
  }
  buf[i] = '\0';
  _reverse(buf);
}

static const char *_parse_flags(const char *f, _format_t *fs) {
  while (*f) {
    if (*f == '-')
      fs->flag_minus = 1;
    else if (*f == '+')
      fs->flag_plus = 1;
    else if (*f == ' ')
      fs->flag_space = 1;
    else if (*f == '0')
      fs->flag_zero = 1;
    else if (*f == '#')
      fs->flag_hash = 1;
    else
      break;
    f++;
  }
  return f;
}

static const char *_parse_width(const char *f, _format_t *fs, va_list args) {
  if (*f == '*') {
    fs->width = va_arg(args, int);
    if (fs->width < 0) {
      fs->flag_minus = 1;
      fs->width = -fs->width;
    }
    f++;
  } else {
    while (_is_digit(*f)) {
      fs->width = fs->width * 10 + (*f - '0');
      f++;
    }
  }
  return f;
}

static const char *_parse_precision(const char *f, _format_t *fs,
                                    va_list args) {
  if (*f == '.') {
    f++;
    fs->precision_specified = 1;
    if (*f == '*') {
      fs->precision = va_arg(args, int);
      f++;
    } else {
      while (_is_digit(*f)) {
        fs->precision = fs->precision * 10 + (*f - '0');
        f++;
      }
    }
  }
  return f;
}

static const char *_parse_length(const char *f, _format_t *fs) {
  if (*f == 'h' || *f == 'l' || *f == 'L') {
    fs->length = *f;
    f++;
  }
  return f;
}

static int _apply_width(char *dst, _format_t *fs, char *buf) {
  int len = s21_strlen(buf);
  int pad = fs->width > len ? fs->width - len : 0;
  int written = 0;

  if (!fs->flag_minus) {
    char pad_char = fs->flag_zero && !fs->precision_specified ? '0' : ' ';
    while (pad--)
      dst[written++] = pad_char;
  }

  s21_memcpy(dst + written, buf, len);
  written += len;

  if (fs->flag_minus) {
    while (pad--)
      dst[written++] = ' ';
  }

  return written;
}

static void _float_to_str(char *buf, _format_t *fs, long double value) {
  if (!fs->precision_specified)
    fs->precision = 6;

  long long int_part = (long long)value;
  long double frac = value - int_part;

  long double round = 0.5;
  for (int i = 0; i < fs->precision; i++)
    round /= 10.0;

  frac += round;

  if (frac >= 1.0) {
    int_part++;
    frac -= 1.0;
  }

  char intbuf[64];
  _utoa_base(int_part, 10, intbuf, 0);

  int pos = 0;

  int len = s21_strlen(intbuf);
  s21_memcpy(buf + pos, intbuf, len);
  pos += len;

  if (fs->precision > 0 || fs->flag_hash)
    buf[pos++] = '.';

  for (int i = 0; i < fs->precision; i++) {
    frac *= 10;
    int digit = (int)frac;
    buf[pos++] = '0' + digit;
    frac -= digit;
  }

  buf[pos] = '\0';
}

static int _format_float(char *dst, _format_t *fs, long double value,
                         int negative) {
  char num[256];

  _float_to_str(num, fs, value);

  char buf[512];
  int pos = 0;

  if (negative)
    buf[pos++] = '-';
  else if (fs->flag_plus)
    buf[pos++] = '+';
  else if (fs->flag_space)
    buf[pos++] = ' ';

  int len = s21_strlen(num);
  s21_memcpy(buf + pos, num, len);
  pos += len;

  buf[pos] = '\0';

  return _apply_width(dst, fs, buf);
}

static int _format_exp(char *dst, _format_t *fs, long double value,
                       int negative, int upper) {
  if (!fs->precision_specified)
    fs->precision = 6;

  int exp = 0;

  if (value != 0.0) {
    while (value >= 10.0) {
      value /= 10.0;
      exp++;
    }

    while (value < 1.0) {
      value *= 10.0;
      exp--;
    }
  }

  char num[256];
  _float_to_str(num, fs, value);

  char buf[512];
  int pos = 0;

  if (negative)
    buf[pos++] = '-';
  else if (fs->flag_plus)
    buf[pos++] = '+';
  else if (fs->flag_space)
    buf[pos++] = ' ';

  int len = s21_strlen(num);
  s21_memcpy(buf + pos, num, len);
  pos += len;

  char e = upper ? 'E' : 'e';

  int abs_exp = exp < 0 ? -exp : exp;

  buf[pos++] = e;
  buf[pos++] = exp >= 0 ? '+' : '-';
  buf[pos++] = '0' + abs_exp / 10;
  buf[pos++] = '0' + abs_exp % 10;

  buf[pos] = '\0';

  return _apply_width(dst, fs, buf);
}

static int _write_sign(char *buf, _format_t *fs, int negative) {
  int pos = 0;
  if (negative)
    buf[pos++] = '-';
  else if (fs->flag_plus)
    buf[pos++] = '+';
  else if (fs->flag_space)
    buf[pos++] = ' ';
  return pos;
}

static void _trim_trailing_zeros(char *buf, int hash_flag) {
  if (hash_flag)
    return;

  int len = s21_strlen(buf);
  int dot = -1;
  int exp_pos = -1;

  for (int i = 0; i < len; i++) {
    if (buf[i] == '.' && dot == -1)
      dot = i;
    if (buf[i] == 'e' || buf[i] == 'E') {
      exp_pos = i;
      break;
    }
  }

  if (dot == -1)
    return;

  int end = (exp_pos == -1) ? len - 1 : exp_pos - 1;

  while (end > dot && buf[end] == '0') {
    end--;
  }

  if (end == dot) {
    if (exp_pos == -1) {
      buf[dot] = '\0';
    } else {
      s21_memmove(buf + dot, buf + exp_pos, len - exp_pos + 1);
    }
  } else if (exp_pos != -1) {
    s21_memmove(buf + end + 1, buf + exp_pos, len - exp_pos + 1);
  } else {
    buf[end + 1] = '\0';
  }
}

static int _format_g(char *dst, _format_t *fs, double value, int negative,
                     int upper) {
  if (!fs->precision_specified)
    fs->precision = 6;
  if (fs->precision == 0)
    fs->precision = 1;

  int exp = 0;
  double norm = value;

  if (norm != 0.0) {
    while (norm >= 10.0) {
      norm /= 10.0;
      exp++;
    }
    while (norm < 1.0) {
      norm *= 10.0;
      exp--;
    }
  }

  int use_exp = (exp < -4 || exp >= fs->precision);

  char num[256] = {0};
  _format_t tmp_fs = *fs;
  tmp_fs.flag_plus = 0;
  tmp_fs.flag_space = 0;
  tmp_fs.flag_minus = 0;
  tmp_fs.flag_zero = 0;
  tmp_fs.width = 0;
  tmp_fs.precision_specified = 1;

  if (use_exp) {
    tmp_fs.precision = fs->precision - 1;
    _float_to_str(num, &tmp_fs, norm);

    if (num[0] == '1' && num[1] == '0' && (num[2] == '.' || num[2] == '\0')) {
      norm /= 10.0;
      exp++;
      _float_to_str(num, &tmp_fs, norm);
    }
  } else {
    int frac_precision = fs->precision - (exp + 1);
    if (frac_precision < 0)
      frac_precision = 0;
    tmp_fs.precision = frac_precision;
    _float_to_str(num, &tmp_fs, value);
  }

  char buf[512] = {0};
  int pos = _write_sign(buf, fs, negative);

  int len = s21_strlen(num);
  s21_memcpy(buf + pos, num, len);
  pos += len;

  if (use_exp) {
    int aexp = exp < 0 ? -exp : exp;
    buf[pos++] = upper ? 'E' : 'e';
    buf[pos++] = exp >= 0 ? '+' : '-';
    buf[pos++] = '0' + (aexp / 10) % 10;
    buf[pos++] = '0' + (aexp % 10);
    buf[pos] = '\0';
  } else {
    buf[pos] = '\0';
  }

  _trim_trailing_zeros(buf, fs->flag_hash);

  return _apply_width(dst, fs, buf);
}

static int _format_integer(char *dst, _format_t *fs, uint64_t value,
                           int negative, int base, int upper) {
  char num[256];
  char buf[256];
  char prefix[8] = "";
  char sign[2] = "";
  int pos = 0;

  _utoa_base(value, base, num, upper);

  int num_len = s21_strlen(num);

  if (fs->precision_specified) {
    fs->flag_zero = 0;
    while (num_len < fs->precision) {
      s21_memmove(num + 1, num, num_len + 1);
      num[0] = '0';
      num_len++;
    }
    if (fs->precision == 0 && value == 0) {
      num[0] = '\0';
      num_len = 0;
    }
  }

  if (negative)
    sign[0] = '-';
  else if (fs->flag_plus)
    sign[0] = '+';
  else if (fs->flag_space)
    sign[0] = ' ';
  else
    sign[0] = '\0';

  if (fs->flag_hash) {
    if (base == 8) {
      if (!(num_len > 0 && num[0] == '0')) {
        prefix[0] = '0';
        prefix[1] = '\0';
      }
    } else if (base == 16 && value != 0) {
      prefix[0] = '0';
      prefix[1] = upper ? 'X' : 'x';
      prefix[2] = '\0';
    }
  }

  int sign_len = sign[0] ? 1 : 0;
  int prefix_len = s21_strlen(prefix);
  int total_len = sign_len + prefix_len + num_len;

  if (fs->flag_zero && !fs->flag_minus && !fs->precision_specified &&
      fs->width > total_len) {
    int zero_pad = fs->width - total_len;

    if (sign_len)
      buf[pos++] = sign[0];
    for (int i = 0; i < prefix_len; i++)
      buf[pos++] = prefix[i];
    while (zero_pad-- > 0)
      buf[pos++] = '0';
    for (int i = 0; i < num_len; i++)
      buf[pos++] = num[i];
    buf[pos] = '\0';

    return _apply_width(dst, fs, buf);
  }

  buf[0] = '\0';

  if (sign_len)
    s21_strcat(buf, sign);
  if (prefix_len)
    s21_strcat(buf, prefix);
  s21_strcat(buf, num);

  return _apply_width(dst, fs, buf);
}

static int _format_string(char *dst, _format_t *fs, char *s) {
  char buf[512];
  int len = s21_strlen(s);

  if (fs->precision_specified && fs->precision < len)
    len = fs->precision;

  s21_strncpy(buf, s, len);
  buf[len] = '\0';

  return _apply_width(dst, fs, buf);
}

int s21_sprintf(char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);

  char *start = str;

  while (*format) {
    if (*format == '%') {
      format++;

      _format_t fs = {0};

      format = _parse_flags(format, &fs);
      format = _parse_width(format, &fs, args);
      format = _parse_precision(format, &fs, args);
      format = _parse_length(format, &fs);

      fs.spec = *format;

      int written = 0;

      switch (fs.spec) {
      case 'd':
      case 'i': {
        long long val;
        if (fs.length == 'l')
          val = va_arg(args, long);
        else if (fs.length == 'h')
          val = (short)va_arg(args, int);
        else
          val = va_arg(args, int);

        int neg = val < 0;
        if (neg)
          val = -val;

        written = _format_integer(str, &fs, val, neg, 10, 0);
        break;
      }

      case 'f': {
        long double val;

        if (fs.length == 'L')
          val = va_arg(args, long double);
        else
          val = va_arg(args, double);

        int neg = val < 0;
        if (neg)
          val = -val;

        written = _format_float(str, &fs, (double)val, neg);
        break;
      }

      case 'e':
      case 'E': {
        long double val;

        if (fs.length == 'L')
          val = va_arg(args, long double);
        else
          val = va_arg(args, double);

        int neg = val < 0;
        if (neg)
          val = -val;

        written = _format_exp(str, &fs, (double)val, neg, fs.spec == 'E');
        break;
      }

      case 'g':
      case 'G': {
        long double val;

        if (fs.length == 'L')
          val = va_arg(args, long double);
        else
          val = va_arg(args, double);

        int neg = val < 0;
        if (neg)
          val = -val;

        written = _format_g(str, &fs, (double)val, neg, fs.spec == 'G');
        break;
      }

      case 'u': {
        unsigned long long val;
        if (fs.length == 'l')
          val = va_arg(args, unsigned long);
        else
          val = va_arg(args, unsigned int);

        written = _format_integer(str, &fs, val, 0, 10, 0);
        break;
      }

      case 'o': {
        unsigned long long val = va_arg(args, unsigned int);
        written = _format_integer(str, &fs, val, 0, 8, 0);
        break;
      }

      case 'x':
      case 'X': {
        unsigned long long val = va_arg(args, unsigned int);
        written = _format_integer(str, &fs, val, 0, 16, fs.spec == 'X');
        break;
      }

      case 'p': {
        uintptr_t val = (uintptr_t)va_arg(args, void *);
        fs.flag_hash = 1;
        written = _format_integer(str, &fs, val, 0, 16, 0);
        break;
      }

      case 'c': {
        char tmp[2] = {(char)va_arg(args, int), '\0'};
        written = _apply_width(str, &fs, tmp);
        break;
      }

      case 's': {
        char *s = va_arg(args, char *);
        if (!s)
          s = "(null)";
        written = _format_string(str, &fs, s);
        break;
      }

      case 'n': {
        int *ptr = va_arg(args, int *);
        *ptr = str - start;
        break;
      }

      case '%': {
        *str++ = '%';
        continue;
      }

      default:
        *str++ = fs.spec;
        continue;
      }

      str += written;
    } else {
      *str++ = *format;
    }

    format++;
  }

  *str = '\0';
  va_end(args);
  return str - start;
}

typedef struct {
  const char *s;
  const char *const start;
  const char *f;
  char *buffer;
  const char *lim_s;
  int count;
  int stop;
  int spec;
  int length_mod;
  int width;
  int suppress;
  int is_EOF;
  va_list args;
} Parser_state;

static int _is_space(char c) { return (c >= '\t' && c <= '\r') || c == ' '; }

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

static int _check_sign(Parser_state *state) {
  int sign = 1;
  if (*state->lim_s == '-' || *state->lim_s == '+') {
    sign = (*state->lim_s == '-') ? -1 : 1;
    state->lim_s++;
  }
  return sign;
}

static int _check_base(Parser_state *state, int *status) {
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

static void _check_width(Parser_state *state) {
  int width = 0, digit = 0;
  while ((digit = _hex_to_digit(*state->f)) < 10) {
    width = width * 10 + digit;
    state->f++;
  }
  state->width = width;
}

static void _record_int(Parser_state *state, unsigned long *value, int *sign) {
  if (state->spec == 'o' || state->spec == 'u' || state->spec == 'x' ||
      state->spec == 'X') {
    if (state->length_mod == 'h') {
      unsigned short *ptr = va_arg(state->args, unsigned short *);
      *ptr = *sign * *value;
    } else if (state->length_mod == 'l') {
      unsigned long *ptr = va_arg(state->args, unsigned long *);
      *ptr = *sign * *value;
    } else {
      unsigned int *ptr = va_arg(state->args, unsigned int *);
      *ptr = *sign * *value;
    }
  } else if (state->spec == 'd' || state->spec == 'i') {
    if (state->length_mod == 'h') {
      short *ptr = va_arg(state->args, short *);
      *ptr = *sign * *value;
    } else if (state->length_mod == 'l') {
      long *ptr = va_arg(state->args, long *);
      *ptr = *sign * *value;
    } else {
      int *ptr = va_arg(state->args, int *);
      *ptr = *sign * *value;
    }
  } else if (state->spec == 'p') {
    void **ptr = va_arg(state->args, void **);
    *ptr = (void *)(*sign * *value);
  }
}

static void _record_float(Parser_state *state, long double *value) {
  if (state->length_mod == 'L') {
    long double *ptr = va_arg(state->args, long double *);
    *ptr = *value;
    // TODO по заданию 'l' не применяется к float, делаем для double - нужно
    // добавить тест } else if (state->length_mod == 'l') {
    //   double* ptr = va_arg(state->args, double*);
    //   *ptr = *value;
  } else {
    float *ptr = va_arg(state->args, float *);
    *ptr = *value;
  }
}

static int _initial_setup(Parser_state *state) {
  if (state->spec != 'c') {
    while (_is_space(*state->s))
      state->s++;
  }

  int len = s21_strlen(state->s);
  if (len == 0) {
    state->stop = 1;
    if (state->count == 0)
      state->is_EOF = 1;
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

static void _parse_int(Parser_state *state) {
  if (!_initial_setup(state))
    return;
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

static void _parse_float(Parser_state *state) {
  if (!_initial_setup(state))
    return;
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
        value = exp_sign == -1 ? value / pow(2, exp) : value * pow(2, exp);
      else
        value = exp_sign == -1 ? value / pow(10, exp) : value * pow(10, exp);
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

static void _parse_char(Parser_state *state) {
  if (!_initial_setup(state))
    return;
  if (!state->suppress) {
    if (state->length_mod == 'l') {
      wchar_t *ptr = va_arg(state->args, wchar_t *);
      while (*state->lim_s != '\0') {
        *ptr++ = *state->lim_s++;
      }
    } else {
      char *ptr = va_arg(state->args, char *);
      while (*state->lim_s != '\0') {
        *ptr++ = *state->lim_s++;
      }
    }
    state->count++;
  }
  state->s += state->width;
}

static void _parse_str(Parser_state *state) {
  if (!_initial_setup(state))
    return;
  if (!state->suppress) {
    if (state->length_mod == 'l') {
      wchar_t *ptr = va_arg(state->args, wchar_t *);
      while (*state->lim_s != '\0' && !_is_space(*state->lim_s)) {
        *ptr++ = *state->lim_s++;
      }
      *ptr = L'\0';
    } else {
      char *ptr = va_arg(state->args, char *);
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

static void _parse_count(Parser_state *state) {
  int *ptr = va_arg(state->args, int *);
  *ptr = state->s - state->start;
}

static void _call_parser(Parser_state *state) {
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

int s21_sscanf(const char *str, const char *format, ...) {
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
      if (*state.s != '%') {
        state.stop = 1;
        while (_is_space(*state.s))
          state.s++;
        if (*state.s == '\0')
          state.is_EOF = 1;
      }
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
      while (_is_space(*state.s))
        state.s++;
    } else {
      if (*state.s != *state.f)
        state.stop = 1;
      state.s++;
    }
  }

  if (state.count == 0 && state.is_EOF == 1)
    state.count = -1;
  va_end(state.args);
  free(state.buffer);
  return state.count;
}

char *s21_strchr(const char *str, int c) {
  char *result = S21_NULL;
  if (!str)
    return result;

  unsigned char uc = (unsigned char)c;
  while (*str && (unsigned char)*str != uc)
    str++;
  if ((unsigned char)*str == uc)
    result = (char *)str;

  return result;
}

char *s21_strstr(const char *haystack, const char *needle) {
  char *result = S21_NULL;
  if (!haystack || !needle)
    return result;
  if (*needle == '\0')
    return (char *)haystack;

  s21_size needle_len = s21_strlen(needle);
  s21_size haystack_len = s21_strlen(haystack);
  if (needle_len > haystack_len)
    return result;

  for (s21_size i = 0; i <= haystack_len - needle_len && !result; i++) {
    s21_size j = 0;
    while (j < needle_len && haystack[i + j] == needle[j])
      j++;
    if (j == needle_len)
      result = (char *)(haystack + i);
  }

  return result;
}

char *s21_strtok(char *str, const char *delim) {
  static char *last_token = S21_NULL;
  char *result = S21_NULL;

  if (str)
    last_token = str;
  if (last_token && *last_token) {
    byte delim_table[256] = {0};
    if (delim) {
      for (s21_size i = 0; delim[i]; i++)
        delim_table[(byte)delim[i]] = 1;
    }

    char *token_start = last_token;
    while (*token_start && delim_table[(byte)*token_start])
      token_start++;

    if (*token_start) {
      char *token_end = token_start;
      while (*token_end && !delim_table[(byte)*token_end])
        token_end++;

      if (*token_end) {
        *token_end = '\0';
        last_token = token_end + 1;
      } else {
        last_token = S21_NULL;
      }

      result = token_start;
    } else {
      last_token = S21_NULL;
    }
  }

  return result;
}

char* s21_strpbrk(const char* str1, const char* str2) {
  if (str1 == S21_NULL || str2 == S21_NULL) return S21_NULL;
  for (const char* s = str1; *s != '\0'; s++) {
    for (const char* a = str2; *a != '\0'; a++) {
      if (*s == *a) return (char*)s;
    }
  }
  return S21_NULL;
}

static s21_size s21_int_to_str(int value, char* buf) {
  unsigned long long num = 0;
  s21_size pos = 0;
  if (value < 0) {
    buf[pos++] = '-';
    num = (unsigned long long)(-(long long)value);
  } else {
    num = (unsigned long long)value;
  }
  char tmp[32];
  s21_size len = 0;
  do {
    tmp[len++] = (char)('0' + (num % 10));
    num /= 10;
  } while (num > 0);
  for (s21_size i = 0; i < len; i++) {
    buf[pos + i] = tmp[len - 1 - i];
  }
  buf[pos + len] = '\0';
  return pos + len;
}

static void s21_copy_str(char* dest, const char* src) {
  while (*src) {
    *dest++ = *src++;
  }
  *dest = '\0';
}

char* s21_strerror(int errnum) {
#if defined(__APPLE__)
  static const char* s21_errlist[] = {
      "Undefined error: 0",
      "Operation not permitted",
      "No such file or directory",
      "No such process",
      "Interrupted system call",
      "Input/output error",
      "Device not configured",
      "Argument list too long",
      "Exec format error",
      "Bad file descriptor",
      "No child processes",
      "Resource deadlock avoided",
      "Cannot allocate memory",
      "Permission denied",
      "Bad address",
      "Block device required",
      "Resource busy",
      "File exists",
      "Cross-device link",
      "Operation not supported by device",
      "Not a directory",
      "Is a directory",
      "Invalid argument",
      "Too many open files in system",
      "Too many open files",
      "Inappropriate ioctl for device",
      "Text file busy",
      "File too large",
      "No space left on device",
      "Illegal seek",
      "Read-only file system",
      "Too many links",
      "Broken pipe",
      "Numerical argument out of domain",
      "Result too large",
      "Resource temporarily unavailable",
      "Operation now in progress",
      "Operation already in progress",
      "Socket operation on non-socket",
      "Destination address required",
      "Message too long",
      "Protocol wrong type for socket",
      "Protocol not available",
      "Protocol not supported",
      "Socket type not supported",
      "Operation not supported",
      "Protocol family not supported",
      "Address family not supported by protocol family",
      "Address already in use",
      "Can't assign requested address",
      "Network is down",
      "Network is unreachable",
      "Network dropped connection on reset",
      "Software caused connection abort",
      "Connection reset by peer",
      "No buffer space available",
      "Socket is already connected",
      "Socket is not connected",
      "Can't send after socket shutdown",
      "Too many references: can't splice",
      "Operation timed out",
      "Connection refused",
      "Too many levels of symbolic links",
      "File name too long",
      "Host is down",
      "No route to host",
      "Directory not empty",
      "Too many processes",
      "Too many users",
      "Disc quota exceeded",
      "Stale NFS file handle",
      "Too many levels of remote in path",
      "RPC struct is bad",
      "RPC version wrong",
      "RPC prog. not avail",
      "Program version wrong",
      "Bad procedure for program",
      "No locks available",
      "Function not implemented",
      "Inappropriate file type or format",
      "Authentication error",
      "Need authenticator",
      "Device power is off",
      "Device error",
      "Value too large to be stored in data type",
      "Bad executable (or shared library)",
      "Bad CPU type in executable",
      "Shared library version mismatch",
      "Malformed Mach-o file",
      "Operation canceled",
      "Identifier removed",
      "No message of desired type",
      "Illegal byte sequence",
      "Attribute not found",
      "Bad message",
      "EMULTIHOP (Reserved)",
      "No message available on STREAM",
      "ENOLINK (Reserved)",
      "No STREAM resources",
      "Not a STREAM",
      "Protocol error",
      "STREAM ioctl timeout",
      "Operation not supported on socket",
      "Policy not found",
      "State not recoverable",
      "Previous owner died",
      "Interface output queue is full"};
  static const char* s21_unknown_prefix = "Unknown error: ";
#elif defined(__linux__)
  static const char* s21_errlist[] = {
      "Success",
      "Operation not permitted",
      "No such file or directory",
      "No such process",
      "Interrupted system call",
      "Input/output error",
      "No such device or address",
      "Argument list too long",
      "Exec format error",
      "Bad file descriptor",
      "No child processes",
      "Resource temporarily unavailable",
      "Cannot allocate memory",
      "Permission denied",
      "Bad address",
      "Block device required",
      "Device or resource busy",
      "File exists",
      "Invalid cross-device link",
      "No such device",
      "Not a directory",
      "Is a directory",
      "Invalid argument",
      "Too many open files in system",
      "Too many open files",
      "Inappropriate ioctl for device",
      "Text file busy",
      "File too large",
      "No space left on device",
      "Illegal seek",
      "Read-only file system",
      "Too many links",
      "Broken pipe",
      "Numerical argument out of domain",
      "Numerical result out of range",
      "Resource deadlock avoided",
      "File name too long",
      "No locks available",
      "Function not implemented",
      "Directory not empty",
      "Too many levels of symbolic links",
      "Unknown error 41",
      "No message of desired type",
      "Identifier removed",
      "Channel number out of range",
      "Level 2 not synchronized",
      "Level 3 halted",
      "Level 3 reset",
      "Link number out of range",
      "Protocol driver not attached",
      "No CSI structure available",
      "Level 2 halted",
      "Invalid exchange",
      "Invalid request descriptor",
      "Exchange full",
      "No anode",
      "Invalid request code",
      "Invalid slot",
      "Bad font file format",
      "Device not a stream",
      "No data available",
      "Timer expired",
      "Out of streams resources",
      "Machine is not on the network",
      "Package not installed",
      "Object is remote",
      "Link has been severed",
      "Advertise error",
      "Srmount error",
      "Communication error on send",
      "Protocol error",
      "Multihop attempted",
      "RFS specific error",
      "Bad message",
      "Value too large for defined data type",
      "Name not unique on network",
      "File descriptor in bad state",
      "Remote address changed",
      "Can not access a needed shared library",
      "Accessing a corrupted shared library",
      ".lib section in a.out corrupted",
      "Attempting to link in too many shared libraries",
      "Cannot exec a shared library directly",
      "Invalid or incomplete multibyte or wide character",
      "Interrupted system call",
      "Streams pipe error",
      "Too many users",
      "Socket operation on non-socket",
      "Destination address required",
      "Message too long",
      "Protocol wrong type for socket",
      "Protocol not available",
      "Protocol not supported",
      "Socket type not supported",
      "Operation not supported",
      "Protocol family not supported",
      "Address family not supported by protocol",
      "Address already in use",
      "Cannot assign requested address",
      "Network is down",
      "Network is unreachable",
      "Network dropped connection on reset",
      "Software caused connection abort",
      "Connection reset by peer",
      "No buffer space available",
      "Transport endpoint is already connected",
      "Transport endpoint is not connected",
      "Cannot send after transport endpoint shutdown",
      "Too many references: cannot splice",
      "Connection timed out",
      "Connection refused",
      "Host is down",
      "No route to host",
      "Operation already in progress",
      "Operation now in progress",
      "Stale file handle",
      "Structure needs cleaning",
      "Not a XENIX named type file",
      "No XENIX semaphores available",
      "Is a named type file",
      "Remote I/O error",
      "Disk quota exceeded",
      "No medium found",
      "Wrong medium type",
      "Operation canceled",
      "Required key not available",
      "Key has expired",
      "Key has been revoked",
      "Key was rejected by service",
      "Owner died",
      "State not recoverable",
      "Operation not possible due to RF-kill",
      "Memory page has hardware error"};
  static const char* s21_unknown_prefix = "Unknown error ";
#else
  static const char* s21_errlist[] = {"Unknown error: 0"};
  static const char* s21_unknown_prefix = "Unknown error: ";
#endif
  static char buffer[128];
  s21_size errlist_size = sizeof(s21_errlist) / sizeof(s21_errlist[0]);
  if (errnum >= 0 && (s21_size)errnum < errlist_size) {
    return (char*)s21_errlist[errnum];
  }
  s21_copy_str(buffer, s21_unknown_prefix);
  s21_size prefix_len = s21_strlen(buffer);
  s21_int_to_str(errnum, buffer + prefix_len);
  return buffer;
}

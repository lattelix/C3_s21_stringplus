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
    if (ptr[i] == (byte)c) result = (void *)&ptr[i];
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
  for (s21_size i = 0; i < n; i++) ((byte *)dest)[i] = ((byte *)src)[i];
  return dest;
}

void *s21_memset(void *str, int c, s21_size n) {
  for (s21_size i = 0; i < n; i++) ((byte *)str)[i] = (byte)c;
  return str;
}

char *s21_strncat(char *dest, const char *src, s21_size n) {
  char *inner = dest + s21_strlen(dest);
  for (s21_size i = 0; i < n && *(src + i); i++) *(inner++) = *(src + i);
  *(++inner) = '\0';
  return dest;
}

void s21_strcat(char *dest, const char *src) {
  while (*dest) dest++;
  while ((*dest++ = *src++));
}

char *s21_strchr(const char *str, int c) {
  int pos = -1;
  for (s21_size i = 0; i < s21_strlen(str) + 1 && (pos == -1); i++)
    if (str[i] == (signed char)c) pos = i;
  return pos == -1
             ? S21_NULL
             : (char *)str +
                   pos;  // TODO преобразование решает проблему от gcc -
                         // warning: return discards ‘const’ qualifier from
                         // pointer target type [-Wdiscarded-qualifiers]
}

int s21_strncmp(const char *str1, const char *str2, s21_size n) {
  int result = 0;
  for (s21_size i = 0; i < n && (str1[i] || str2[i]) && !result;
       i++) {  //(str1[i] || str2[i]) для случая где оба в одно время \0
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
  while (*(str++)) result++;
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
    for (s21_size i = 0; i < n; i++) dest[i] = src[i];
  } else {
    for (s21_size i = n; i > 0; i--) dest[i - 1] = src[i - 1];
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
    while (pad--) dst[written++] = pad_char;
  }

  s21_memcpy(dst + written, buf, len);
  written += len;

  if (fs->flag_minus) {
    while (pad--) dst[written++] = ' ';
  }

  return written;
}

static void _float_to_str(char *buf, _format_t *fs, long double value) {
  if (!fs->precision_specified) fs->precision = 6;

  long long int_part = (long long)value;
  long double frac = value - int_part;

  long double round = 0.5;
  for (int i = 0; i < fs->precision; i++) round /= 10.0;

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

  if (fs->precision > 0 || fs->flag_hash) buf[pos++] = '.';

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
  if (!fs->precision_specified) fs->precision = 6;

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
  if (hash_flag) return;

  int len = s21_strlen(buf);
  int dot = -1;
  int exp_pos = -1;

  for (int i = 0; i < len; i++) {
    if (buf[i] == '.' && dot == -1) dot = i;
    if (buf[i] == 'e' || buf[i] == 'E') {
      exp_pos = i;
      break;
    }
  }

  if (dot == -1) return;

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
  if (!fs->precision_specified) fs->precision = 6;
  if (fs->precision == 0) fs->precision = 1;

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
    if (frac_precision < 0) frac_precision = 0;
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

    if (sign_len) buf[pos++] = sign[0];
    for (int i = 0; i < prefix_len; i++) buf[pos++] = prefix[i];
    while (zero_pad-- > 0) buf[pos++] = '0';
    for (int i = 0; i < num_len; i++) buf[pos++] = num[i];
    buf[pos] = '\0';

    return _apply_width(dst, fs, buf);
  }

  buf[0] = '\0';

  if (sign_len) s21_strcat(buf, sign);
  if (prefix_len) s21_strcat(buf, prefix);
  s21_strcat(buf, num);

  return _apply_width(dst, fs, buf);
}

static int _format_string(char *dst, _format_t *fs, char *s) {
  char buf[512];
  int len = s21_strlen(s);

  if (fs->precision_specified && fs->precision < len) len = fs->precision;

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
          if (neg) val = -val;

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
          if (neg) val = -val;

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
          if (neg) val = -val;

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
          if (neg) val = -val;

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
          if (!s) s = "(null)";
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
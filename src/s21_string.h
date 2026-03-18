#ifndef S21_STRING_H
#define S21_STRING_H

#if defined(__APPLE__)
#define S21_OS_APPLE 1
#elif defined(__linux__)
#define S21_OS_LINUX 1
#endif

#define S21_NULL ((void*)0)

typedef unsigned char byte;
typedef unsigned long s21_size;
typedef unsigned char flag;

/*
 * Finds value in string
 *
 * Scans the initial n bytes of the memory area pointed to by *str for the first
 * instance of c.
 *
 * @param const void *str pointer to a string
 * @param int c value to search
 * @param s21_size n number of bytes to search in
 *
 * @return The memchr() function returns a pointer to the matching byte or NULL
 * if the character does not occur in the given memory area.
 *
 * @autor raymarka
 */
void* s21_memchr(const void* str, int c, s21_size n);

/*
 * Compare memory areas
 *
 * Scans the initial n bytes of the memory area pointed to by *str for the first
 * instance of c.
 *
 * @param const void *str pointer to a string
 * @param int c value to search
 * @param s21_size n number of bytes to search in
 *
 * @return The memchr() function returns a pointer to the matching byte or NULL
 * if the character does not occur in the given memory area.
 *
 * @autor raymarka
 */
int s21_memcmp(const void* str1, const void* str2, s21_size n);

/*
 * Copy memory area
 *
 * The  memcpy()  function  copies n bytes from memory area src to memory area
 * dest.  The memory areas must not overlap.
 *
 * @param void *dest destination memory
 * @param const void *src source of copied bytes
 * @param s21_size n number of bytes to copy from source to destianation
 *
 * @return void*  memcpy() function returns a pointer to dest.
 *
 * @autor raymarka
 */
void* s21_memcpy(void* dest, const void* src, s21_size n);

/*
 * Fill memory with a constant byte
 *
 * The memset() function fills the first n bytes of the memory area pointed to
 * by s with the constant byte c.
 *
 * @param void *str destination memory
 * @param int c byte to replace with
 * @param s21_size n number of bytes to fill
 *
 * @return void*  The memset() function returns a pointer to the memory area s.
 *
 * @autor raymarka
 */
void* s21_memset(void* str, int c, s21_size n);

/*
 * Append non-null bytes from a source array to a string, and null-terminate the
 * result
 *
 * This function appends at most ssize non-null bytes from the array pointed to
 * by src, followed by a null character, to the end of the string pointed to by
 * dst.
 *
 * dst must point to a string contained in a buffer that is large enough, that
 * is, the buffer size must be at least strlen(dst) + strnlen(src, ssize) + 1.
 *
 * @param char *dest destination
 * @param const char *src source
 * @param s21_size n number of bytes to insert
 *
 * @return char * strncat() returns dst.
 *
 * @autor raymarka
 */
char* s21_strncat(char* dest, const char* src, s21_size n);

/**
 * @brief Appends a copy of the source string to the end of the destination
 * string.
 *
 * @param dest - pointer to the destination string (must have enough space).
 * @param src - pointer to the null-terminated string to append.
 *
 * @return - pointer to the resulting destination string.
 * @author orientst
 */
void s21_strcat(char* dest, const char* src);

/*
 * Locate character in string
 *
 * The strchr() function returns a pointer to the first occurrence of the
 * character c in the string s. Here "character" means "byte"; these functions
 * do not work with wide or multibyte characters.
 *
 * @param const char *str string to search in
 * @param int c symbol to search in str (as unsigned)
 *
 * @return char * strncat() returns dst.
 *
 * @autor raymarka
 */
char* s21_strchr(const char* str, int c);

/*
 * Compare two strings
 *
 * The strcmp() function compares the two strings s1 and s2.
 * The locale is not taken into account (for a locale-aware comparison, see
 * strcoll(3)). The comparison is done using unsigned characters.
 *
 * @param const char *str1 string to be compared
 * @param const char *str2 string to compare with
 * @param s21_size n number of symbols to compare
 *
 * @return int strcmp() returns an integer indicating the result of the
 * comparison, as follows:
 * @return  - 0, if the s1 and s2 are equal
 * @return  - a negative value if s1 is less than s2
 * @return  - a positive value if s1 is greater than s2.
 *
 * @autor raymarka
 */
int s21_strncmp(const char* str1, const char* str2, s21_size n);

/*
 * Fill a fixed-size buffer with non-null bytes from a string, padding with null
 * bytes as needed
 *
 * This function copies non-null bytes from the string pointed to by src into
 * the array pointed to by dst.
 *
 * @param char *dest destinations string
 * @param const char *src source of bytes
 * @param s21_size n number of bytes to copy
 *
 * @return char *dest
 *
 * @autor raymarka
 */
char* s21_strncpy(char* dest, const char* src, s21_size n);

/*
 * Get length of a prefix substring
 *
 * The strcspn() function calculates the length of the initial segment of str1
 * which consists entirely of bytes not in str2.
 *
 * @param const char *str1 - string to find prefix in
 * @param const char *str2 - chars to ve not in str1
 *
 * @return s21_size The strcspn() function returns the number of bytes in the
 * initial segment of s which are not in the string str2
 *
 * @autor raymarka
 */
s21_size s21_strcspn(const char* str1, const char* str2);

char* strerror(int errnum);

s21_size s21_strlen(const char* str);
char* s21_strstr(const char* haystack, const char* needle);
char* s21_strtok(char* str, const char* delim);
char* s21_strpbrk(const char* str1, const char* str2);
char* s21_strerror(int errnum);
char* strpbrk(const char* str1, const char* str2);
char* strrchr(const char* str, int c);
char* strstr(const char* haystack, const char* needle);
char* strtok(char* str, const char* delim);

/**
 * @brief Read formatted input from str
 *
 * @param str pointer to the source string to be parsed
 * @param format format string containing specifiers
 * @param ... addresses of variables to which the results will be written
 * @return int - the number of successfully read and assigned fields
 * @author randalza
 */
int s21_sscanf(const char* str, const char* format, ...);

/**
 * @brief Copies a block of memory from one location to another, correctly
 *        handling overlapping memory regions.
 *
 *
 * @param dest - pointer to the destination memory block where bytes will be
 * copied
 * @param src - pointer to the source memory block from which bytes will be
 * copied
 * @param n - number of bytes to copy
 * @author orientst
 */
void s21_memmove(char* dest, const char* src, s21_size n);

/**
 * @brief Creates string according to specified format
 *
 * @param str - pointer to a buffer where final format string will be stored
 * @param format - format in which arguments should be followed further
 * @param ... - consequent argument according to the provided format
 * @return int - returns the number of characters written to the str (excluding
 * null-terminating)
 * @author orientst
 */
int s21_sprintf(char* str, const char* format, ...);

/*
 * Creates copy of str in upperCase
 *
 * @param const char *str
 *
 * @return void* new upper case string allocated in dymanic memory
 *
 * @autor raymarka
 */
void* s21_to_upper(const char* str);

/*
 * Creates copy of str in lower case
 *
 * @param const char *str
 *
 * @return void* new lower case string allocated in dymanic memory
 *
 * @autor raymarka
 */
void* s21_to_lower(const char* str);

/*
 * Inserting str into src at start_index
 *
 * @param const char *src string to insert in
 * @param const char *str string to be inserted
 * @param s21_size start_index pos to insert at
 *
 * @return void* new string allocated in dymanic memory where str inserted into
 * src at start_index
 *
 * @autor raymarka
 */
void* s21_insert(const char* src, const char* str, s21_size start_index);

/*
 * Removing prefix and suffix
 *
 * @param const char *src string to trim
 * @param const char *trim_chars symbols to remove from src
 *
 * @return void* new string allocated in dymanic memory where src is trimmed
 *
 * @autor raymarka
 */
void* s21_trim(const char* src, const char* trim_chars);

#endif

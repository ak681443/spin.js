/* ============================================================================
 * String Library
 * Basic string manipulation functions (no libc available in kernel space)
 * ============================================================================ */

#include "../include/string.h"

size_t strlen(const char *str) {
    size_t len = 0;
    while (str[len]) len++;
    return len;
}

char *strcpy(char *dest, const char *src) {
    char *d = dest;
    while ((*d++ = *src++));
    return dest;
}

char *strncpy(char *dest, const char *src, size_t n) {
    size_t i;
    for (i = 0; i < n && src[i]; i++) {
        dest[i] = src[i];
    }
    for (; i < n; i++) {
        dest[i] = '\0';
    }
    return dest;
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

int strncmp(const char *s1, const char *s2, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (s1[i] != s2[i]) return (unsigned char)s1[i] - (unsigned char)s2[i];
        if (s1[i] == '\0') return 0;
    }
    return 0;
}

char *strcat(char *dest, const char *src) {
    char *d = dest + strlen(dest);
    while ((*d++ = *src++));
    return dest;
}

char *strchr(const char *str, int c) {
    while (*str) {
        if (*str == (char)c) return (char *)str;
        str++;
    }
    return (c == '\0') ? (char *)str : NULL;
}

static char *strtok_state = NULL;

char *strtok(char *str, const char *delim) {
    if (str) strtok_state = str;
    if (!strtok_state) return NULL;

    /* Skip leading delimiters */
    while (*strtok_state) {
        bool is_delim = false;
        for (const char *d = delim; *d; d++) {
            if (*strtok_state == *d) { is_delim = true; break; }
        }
        if (!is_delim) break;
        strtok_state++;
    }

    if (*strtok_state == '\0') {
        strtok_state = NULL;
        return NULL;
    }

    char *token = strtok_state;

    /* Find end of token */
    while (*strtok_state) {
        for (const char *d = delim; *d; d++) {
            if (*strtok_state == *d) {
                *strtok_state = '\0';
                strtok_state++;
                return token;
            }
        }
        strtok_state++;
    }

    strtok_state = NULL;
    return token;
}

void itoa(int value, char *str, int base) {
    char *p = str;
    char *p1, *p2;
    unsigned int uvalue;
    int negative = 0;

    if (base == 10 && value < 0) {
        negative = 1;
        uvalue = (unsigned int)(-value);
    } else {
        uvalue = (unsigned int)value;
    }

    do {
        int remainder = uvalue % base;
        *p++ = (remainder < 10) ? '0' + remainder : 'a' + remainder - 10;
        uvalue /= base;
    } while (uvalue);

    if (negative) *p++ = '-';
    *p = '\0';

    /* Reverse string */
    p1 = str;
    p2 = p - 1;
    while (p1 < p2) {
        char tmp = *p1;
        *p1 = *p2;
        *p2 = tmp;
        p1++;
        p2--;
    }
}

int atoi(const char *str) {
    int result = 0;
    int sign = 1;

    while (*str == ' ') str++;
    if (*str == '-') { sign = -1; str++; }
    else if (*str == '+') { str++; }

    while (*str >= '0' && *str <= '9') {
        result = result * 10 + (*str - '0');
        str++;
    }

    return sign * result;
}

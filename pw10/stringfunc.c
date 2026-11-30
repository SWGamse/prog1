#include "stringfunc.h"
#include <limits.h>
#include <stddef.h>
#include <stdio.h>

static int is_number(char c) {
    return c <= '9' && c >= '0' ? 1 : 0;
}

static int is_space(char c) {
    if (c == ' ' || c == '\t' || c == '\n' || c == '\r') return 1;
    return 0;
}

// В последующих функциях для диапазонах используются 16ричные представления символов в KOI8-R
static int is_letter(unsigned char c) {
    if ((c >= 0xC0 && c <= 0xDF) || (c >= 0xE0) || (c == 0xA3) || (c == 0xB3)) {
        return 1;
    }
    if ((c >= 0x41 && c <= 0x5A) || (c >= 0x61 && c <= 0x7A)) {
        return 1;
    }
    return 0;
}

static int is_lower(unsigned char c) {
    return (c >= 0x61 && c <= 0x7A) || (c >= 0xC0 && c <= 0xDF) || (c == 0xA3) ? 1 : 0;
}

static int is_upper(unsigned char c) {
    return (c >= 0x41 && c <= 0x5A) || (c >= 0xE0) || (c == 0xB3) ? 1 : 0;
}

static unsigned char to_lower(unsigned char c) {
    if (c >= 0x41 && c <= 0x5A) return c+0x20;
    if (c >= 0xE0) return c-0x20;
    if (c == 0xB3) return 0xA3;
    return c;
}

static unsigned char to_upper(unsigned char c) {
    if (c >= 0x61 && c <= 0x7A) return c-0x20;
    if (c >= 0xC0 && c <= 0xDF) return c+0x20;
    if (c == 0xA3) return 0xB3;
    return c;
}

static int char_equal_ignore_case(unsigned char a, unsigned char b) {
    return to_lower(a) == to_lower(b) ? 1 : 0;
}

int str_length(const unsigned char *str) {
    int counter = 0;
    while (*(str+counter) != '\0') {
        if (counter == INT_MAX) { // проверка на переполнение
            return -1;
        }
        counter++;
    }
    return counter;
}

int str_compare(const unsigned char *a, const unsigned char *b) {
    int pointer = 0;
    while (*(a+pointer) != '\0' || *(b+pointer) != '\0') {
        if (*(a+pointer) == '\0' && *(b+pointer) != '\0') {
            return -1;
        } else if (*(a+pointer) != '\0' && *(b+pointer) == '\0')
        {
            return 1;
        }
        if (*(a+pointer) - *(b+pointer) != 0) return *(a+pointer) - *(b+pointer);
        pointer++;
    }
    return 0;
}

static void str_copy(unsigned char *dest, const unsigned char *src) {
    int pointer = 0;
    while (*(src+pointer) != '\0') {
        *(dest + pointer) = *(src + pointer);
        pointer++;
    }
    *(dest + pointer) = '\0';
}

static void str_concat(unsigned char *dest, const unsigned char *src) {
    int start_point = str_length(dest);
    str_copy(dest+start_point, src);
}

static const unsigned char *str_find_char(const unsigned char *str, unsigned char c) {
    int l = str_length(str);
    for (int i = 0; i <= l; i++) {
        if (*(str + i) == c) {
            return str+i;
        }
    }
    return NULL;
}

static void count_character(unsigned long *frequency, unsigned char c) {
    *(frequency+c) += 1;
}

int char_frequency(void) {
    unsigned long frequency[256] = {0};
    int temp;

    while ((temp=getchar()) != EOF) {
        count_character(frequency, (unsigned char) temp);
    }

    for (int i = 0; i < 256; i++) {
        if (*(frequency + i) != 0) {
            if (i == 0x09) { // HEX of \t
                printf("\\t\t%lu\n", *(frequency+i)); 
            }
            else if (i == 0x0A) { // HEX of \n
                printf("\\n\t%lu\n", *(frequency+i));
            }
            else if (i == 0x0D) { // HEX of \r
                printf("\\r\t%lu\n", *(frequency+i));
            }
            else {
                printf("%c\t%lu\n", i, *(frequency+i));
            }
        }
    }

    if (ferror(stdin)) {
        return 1;
    }

    return 0;
}

int append_exclamation(void) {
    int line_not_empty = 0;
    int c;
    while ((c = getchar()) != EOF) {
        if (c == '\n') {
            if (line_not_empty == 1) {
                putchar('!');
            }

            putchar('\n');
            line_not_empty = 0;
            continue;
        }
        line_not_empty = 1;
        putchar(c);
    }

    if (ferror(stdin)) {
        return 1;
    }

    if (line_not_empty) {
        putchar('!');
    }

    return 0;
}
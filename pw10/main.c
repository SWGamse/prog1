#include <stdio.h>
#include "stringfunc.h"

/*ENCODING: KOI8-R*/
int main(int argc, char *argv[]) {
    if (argc == 1) {
        fprintf(stderr, "No arguments\n");
        return 2;
    }
    else if (argc > 2) {
        fprintf(stderr, "Too many arguments\n");
        return 2;
    }
    if (argv[1][0] == '1' && argv[1][1] == '\0') {
        return char_frequency();
    }
    else if (str_compare((const unsigned char *) argv[1], (const unsigned char *) "2/7") == 0) {
        return append_exclamation();
    }
    else if (str_compare((const unsigned char *) argv[1], (const unsigned char *) "3/3") == 0) {
        return longest_basic_word();
    }
    else if (str_compare((const unsigned char *) argv[1], (const unsigned char *) "4/5") == 0) {
        return invert_case();
    }
    else {
        fprintf(stderr, "Используйте: ./main <маршрут> [параметр] < input > output\n");
        return 4;
    }
}
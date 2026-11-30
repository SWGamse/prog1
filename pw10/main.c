#include <stdio.h>
#include "stringfunc.h"

/*ENCODING: KOI8-R*/
int main(int argc, char *argv[]) {
    if (argc == 1) {
        fprintf(stderr, "No arguments\n");
        return 1;
    }
    else if (argc > 2) {
        fprintf(stderr, "Too many arguments\n");
        return 1;
    }
    if (argv[1][0] == '1' && argv[1][1] == '\0') {
        return char_frequency();
    }
    else if (str_compare(argv[1], "2/7") == 0) {
        return append_exclamation();
    }
    else {
        fprintf(stderr, "Incorrect argument format\n");
        return 1;
    }
}



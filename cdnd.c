#include "roll.h"
#include <stdio.h>
#include <stdlib.h>

#define DEBUG 0

int main(int argc, char* argv[]) {
    if (argc < 2) {
        puts("Please provide a string to parse");
        exit(1);
    }

    parse(argv[1]);

    #if DEBUG
    {
        printf("%s %s %s %c\n", roll.count_c, roll.die_c, roll.mod_c, *roll.mod_t);
        printf("%lu %lu %ld\n", die.count, die.die, die.mod);
    }
    #endif

    printf("%ld\n", run());
    exit(0); 
}

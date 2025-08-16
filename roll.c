#include "roll.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Null initalize my global mutable state (for safety) */
die_t die = {0};
roll_t roll = {
    0,
    /* Avoids a segfault */
    .mod_c = ""
};

static char numeral[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

struct parser_t {
    char curr;
    size_t count;
    int section;
    bool hasmod;
};

bool is_num(char);

void parse(char *str) {
    size_t temp;
    /*  Grammar is of the form
     *  [0-9]+d[0-9]+((\+|-)[0-9]+)?
     */

    /* The temptation to make this a global was *very* strong */
    struct parser_t parser = {0};
    for (parser.curr = str[parser.count]; is_num(parser.curr); parser.curr = str[++parser.count]) {}

    if (parser.curr != 'd') {
        goto exit;
    } else {
        roll.d_c = str + parser.count;
        parser.curr = str[++parser.count];
    }

    roll.count_c = str;
    roll.die_c = str + parser.count;

    for (; is_num(parser.curr); parser.curr = str[++parser.count]) {}

    /* Check if this is the end of the string or there's a '+'/'-'. If neither, exit. */
    switch (parser.curr) {
        case '\0': goto populate;
        case '+':
        case '-':
            break;
        default: goto exit;
    }

    roll.mod_t= str + parser.count;
    roll.mod_c = roll.mod_t + 1;

    temp = parser.count + 1;
    /* Give warning if no number after modifier sign */
    for (parser.curr = str[++parser.count]; is_num(parser.curr); parser.curr = str[++parser.count]) {}
    if (temp == parser.count)
        goto exit_mod;

    /* ensure this is the end of the string */
    if (str[parser.count] != '\0')
        goto exit; 

populate:
    /* Populate `die` */
    die.count = atoi(roll.count_c);
    die.die = atoi(roll.die_c);

    /* populates with 0 if mod_c is empty */
    die.mod = atoi(roll.mod_t);
    if (*roll.mod_c == '-')
        die.mod = -die.mod;

    return;

exit_mod:
    puts("Please provide a number after the +/-");
exit:
    puts("Could not parse roll");
    exit(1);
}

bool is_num(char chr) {
    size_t i;
    for (i = 0; i < sizeof(numeral); i++) {
        if (chr == numeral[i]) {
            return true;
        }
    }
    return false;
}

#define DEBUG 0

int64_t run(void) {
    #if DEBUG
    FILE *uptime;
    uint64_t time;
    #endif

    uint64_t val;
    size_t i;
    
    /* This was because unix time is in seconds, and I was running my
       program multiple times a second, which is annoying.
    */
    #if DEBUG
    {
        uptime = fopen("/proc/uptime", "r");
        fscanf(uptime, "%f", (float*)&time);
        srand(time);
    }
    #else
    {
        srand(time(NULL));
    }
    #endif


    for (i = 0, val = 0; i < die.count; i++, val += ((rand() % die.die) + 1)) {}
    return (val + die.mod);
}


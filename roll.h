#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

typedef struct roll_t {
    char *count_c;
    char *d_c;
    char *die_c;
    char *mod_t;
    char *mod_c;
} roll_t;

typedef struct die_t {
    uint64_t count;  
    uint64_t die;  

    int64_t mod;
} die_t;

extern die_t die;
extern roll_t roll;

void parse(char*);
int64_t run(void);

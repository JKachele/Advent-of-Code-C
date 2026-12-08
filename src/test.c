/*************************************************
 *File----------test
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Mar 20, 2024 16:22:38 EDT
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "util/util.h"

int main(int argc, char *argv[]) {
        printf("Hello, World!\n");

        char *str = "1254lkjbasl kb";
        int i = strtol(str, NULL, 10);

        printf("%d - %s\n", i, str);

        return 0;
}


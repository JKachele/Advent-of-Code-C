/*************************************************
 *File----------src/2015/Day10.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 12:04:53 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

typedef tal(int) talint;

struct input {
        talint start;
};

talint nextNum(talint cur) {
        talint next = tal_init();

        int curDigit = cur.array[0];
        int digitCount = 1;
        for (int i = 1; i < (int)cur.length; i++) {
                int digit = cur.array[i];
                if (digit == curDigit) {
                        digitCount++;
                } else {
                        tal_add(next, digitCount);
                        tal_add(next, curDigit);
                        curDigit = digit;
                        digitCount = 1;
                }
        }
        tal_add(next, digitCount);
        tal_add(next, curDigit);

        return next;
}

void part1_2(struct input *input) {
        talint cur = input->start;
        for (int i = 0; i < 40; i++) {
                talint next = nextNum(cur);
                tal_destroy(cur);
                cur = next;
        }
        printf("Part 1: Result Length = %lu\n\n", cur.length);

        for (int i = 0; i < 10; i++) {
                talint next = nextNum(cur);
                tal_destroy(cur);
                cur = next;
        }
        printf("Part 2: Result Length = %lu\n", cur.length);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;
        for (int i = 0; str[i] != '\0'; i++) {
                tal_add(input.start, str[i] - '0');
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day10.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day10.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day10.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        }
        // llist_print(ll, printInput);

        struct input input = parseInput(ll);
        llist_free(ll);
        clock_t parse = clock();
        part1_2(&input);
        clock_t pt1 = clock();
        clock_t end = clock();

        double parseTime = ((double)(parse - begin) / CLOCKS_PER_SEC) * 1000;
        double pt1Time = ((double)(pt1 - parse) / CLOCKS_PER_SEC) * 1000;
        double totalTime = ((double)(end - begin) / CLOCKS_PER_SEC) * 1000;
        printf("Execution Time (ms) - Input Parse: %f, Part1/2: %f, Total: %f\n", 
                        parseTime, pt1Time, totalTime);

        return 0;
}


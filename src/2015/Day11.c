/*************************************************
 *File----------src/2015/Day11.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 12:23:43 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

struct input {
        u8 oldPaswd[8];
};

void incPasswd(u8 passwd[]) {
        passwd[7]++;
        for (int i = 7; i > 0; i--) {
                if (passwd[i] == 26) {
                        passwd[i] = 0;
                        passwd[i-1]++;
                } else {
                        break;
                }
        }
        if (passwd[0] == 26) {
                passwd[0] = 0;
        }
        bool foundBad = false;
        for (int i = 0; i < 8; i++) {
                char c = passwd[i];
                if (foundBad) {
                        passwd[i] = 0;
                } else if (c == 'i' - 'a' || c == 'o' - 'a' || c == 'l' - 'a') {
                        passwd[i]++;
                        foundBad = true;
                }
        }
}

bool isValid(u8 passwd[]) {
        // Increasing straight of at least three letters
        int prev = -10;
        int straightLen = 0;
        for (int i = 0; i < 8; i++) {
                if (passwd[i] == prev + 1) {
                        straightLen++;
                } else {
                        straightLen = 1;
                }
                if (straightLen >= 3) {
                        break;
                }
                prev = passwd[i];
        }
        if (straightLen < 3) {
                return false;
        }

        // Cannot contain i, o, or l
        // Done in increment function

        // Contain at least two different, non-overlapping pairs of letters
        int numPairs = 0;
        for (int i = 0; i < 7; i++) {
                if (passwd[i] == passwd[i+1]) {
                        numPairs++;
                        i++;
                }
        }
        if (numPairs < 2) {
                return false;
        }

        return true;
}

void part1(struct input *input) {
        u8 *curPasswd = input->oldPaswd;
        do {
                incPasswd(curPasswd);
        } while (!isValid(curPasswd));

        char passwd[9] = {0};
        for (int i = 0; i < 8; i++) {
                passwd[i] = curPasswd[i] + 'a';
        }

        printf("Part 1: Next Password = %s\n\n", passwd);
}

void part2(struct input *input) {
        u8 *curPasswd = input->oldPaswd;
        do {
                incPasswd(curPasswd);
        } while (!isValid(curPasswd));

        char passwd[9] = {0};
        for (int i = 0; i < 8; i++) {
                passwd[i] = curPasswd[i] + 'a';
        }

        printf("Part 2: Next Password = %s\n", passwd);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;
        for (int i = 0; i < 8; i++) {
                input.oldPaswd[i] = str[i] - 'a';
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day11.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day11.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day11.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        }
        // llist_print(ll, printInput);

        struct input input = parseInput(ll);
        llist_free(ll);
        clock_t parse = clock();
        part1(&input);
        clock_t pt1 = clock();
        part2(&input);
        clock_t end = clock();

        double parseTime = ((double)(parse - begin) / CLOCKS_PER_SEC) * 1000;
        double pt1Time = ((double)(pt1 - parse) / CLOCKS_PER_SEC) * 1000;
        double pt2Time = ((double)(end - pt1) / CLOCKS_PER_SEC) * 1000;
        double totalTime = ((double)(end - begin) / CLOCKS_PER_SEC) * 1000;
        printf("Execution Time (ms) - Input Parse: %f, Part1: %f, Part2: %f, Total: %f\n", 
                        parseTime, pt1Time, pt2Time, totalTime);
        // printf("Execution Time (ms) - Input Parse: %f, Part1/2: %f, Total: %f\n", 
        //                 parseTime, pt1Time, totalTime);

        return 0;
}


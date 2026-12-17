/*************************************************
 *File----------src/2026/Day08.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 08, 2026 07:37:00 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <math.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

typedef tal(char) talchar;

struct input {
        talchar seed;
        int start;
        int length;
};

u64 getRow(u64 index, u64 seedLen) {
        double d = ((double)(index - seedLen) * 8) + 1;
        d = sqrt(d) - 1;
        d /= 2;
        return (u64)d;
}

u64 getRowIndex(u64 index, u64 seedLen, u64 row) {
        u64 rowStart = ((row * (row + 1)) / 2) + seedLen;
        return index - rowStart;
}

void part1(struct input *input) {
        talchar seed = tal_init();
        tal_copy(input->seed, seed);
        int start = input->start - 1;
        int length = input->length;

        u64 reqLength = start + length;
        int n = 0;
        while (seed.length < reqLength) {
                for (int i = n*2; i >= n; i--) {
                        tal_add(seed, seed.array[i]);
                }
                n++;
        }

        char passwd[length+1];
        passwd[length] = '\0';
        for (int i = 0; i < length; i++) {
                passwd[i] = seed.array[start+i];
        }

        printf("Part 1: Password = %s\n\n", passwd);
}

void part2(struct input *input) {
        talchar seed = tal_init();
        tal_copy(input->seed, seed);
        u64 start = ((u64)input->start + 100000000000000) - 1;
        int length = input->length;

        u64 seedLen = seed.length;
        char passwd[length+1];
        passwd[length] = '\0';
        for (int i = 0; i < length; i++) {
                u64 index = start + i;
                while (index >= seedLen) {
                        u64 row = getRow(index, seedLen);
                        u64 rowIndex = getRowIndex(index, seedLen, row);
                        index = (row * 2) - rowIndex;
                }
                passwd[i] = seed.array[index];
        }

        printf("Part 2: Password = %s\n", passwd);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        llNode *cur = ll->head;
        char *str = (char*)cur->data;
        str += 6;
        while (*str != '\0') {
                tal_add(input.seed, *str);
                str++;
        }

        cur = cur->next;
        str = (char*)cur->data;
        input.start = strtol(str + 16, NULL, 10);

        cur = cur->next;
        str = (char*)cur->data;
        input.length = strtol(str + 17, NULL, 10);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day08.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day08.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day08.txt";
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


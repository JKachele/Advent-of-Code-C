/*************************************************
 *File----------src/2026/Day04.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Friday Dec 04, 2026 08:32:35 EST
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
        int numCodes;
        talint *codes;
};

void printCode(talint code) {
        char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
        tal_for(code, i) {
                int col = code.array[i];
                printf("%c", col >= 0 ? colors[col] : '?');
        }
        printf("\n");
}

int numCodeInstrs(talint code) {
        bool colors[6] = {0};
        int numColors = 0;
        tal_for(code, i) {
                int color = code.array[i];
                if (color != -1 && !colors[color]) {
                        colors[color] = true;
                        numColors++;
                }
        }

        if (numColors == 0 || numColors == 1) {
                return 1;
        }

        // Check every 2, 3, 4... colors, if they all match or are unknown, that is the instr length
        int numInstr = 2;
        for (;;) {
                bool valid = true;
                for (int i = 0; i < numInstr; i++) {
                        int color = -1;
                        for (int j = i; j < (int)code.length; j += numInstr) {
                                if (code.array[j] == -1) { continue; }
                                if (color == -1) {
                                        color = code.array[j];
                                        continue;
                                }
                                if (code.array[j] != color) {
                                        valid = false;
                                        break;
                                }
                        }
                        if (!valid) {
                                break;
                        }
                }
                if (valid) {
                        break;
                }
                numInstr++;
        }

        return numInstr;
}

void part1(struct input *input) {
        int numCodes = input->numCodes;
        talint *codes = input->codes;

        int numInstrs = 0;
        for (int i = 0; i < numCodes; i++) {
                int instrs = numCodeInstrs(codes[i]);
                numInstrs += instrs;
                // printf("%d: ", instrs);
                // printCode(codes[i]);
        }

        printf("Part 1: Instructions = %d\n\n", numInstrs);
}

void part2(struct input *input) {
        int numCodes = input->numCodes;
        talint *codes = input->codes;

        talint code = tal_init();
        for (int i = 0; i < numCodes; i++) {
                tal_for(codes[i], j) {
                        tal_add(code, codes[i].array[j]);
                }
        }

        int numInstrs = numCodeInstrs(code);

        printf("Part 2: Instructions = %d\n", numInstrs);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numCodes = ll->length;
        input.codes = calloc(input.numCodes, sizeof(talint));

        llNode *cur = ll->head;
        for (int i = 0; i < ll->length; i++) {
                char *str = (char*)cur->data;
                input.codes[i] = (talint)tal_init();
                while (*str != '\0') {
                        switch (*str) {
                        case 'r':
                                tal_add(input.codes[i], 0);
                                break;
                        case 'o':
                                tal_add(input.codes[i], 1);
                                break;
                        case 'y':
                                tal_add(input.codes[i], 2);
                                break;
                        case 'g':
                                tal_add(input.codes[i], 3);
                                break;
                        case 'b':
                                tal_add(input.codes[i], 4);
                                break;
                        case 'v':
                                tal_add(input.codes[i], 5);
                                break;
                        default:
                                tal_add(input.codes[i], -1);
                                break;
                        }
                        str++;
                }

                cur = cur->next;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day04.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day04.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day04.txt";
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


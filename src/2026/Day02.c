/*************************************************
 *File----------src/2026/Day02.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 02, 2026 09:18:38 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 2048

struct input {
        int progLen;
        int *prog;
};

void part1(struct input *input) {
        int progLen = input->progLen;
        int *prog = input->prog;

        int color = 0;
        int pos = 0;
        for (int i = 0; i < progLen; i++) {
                int move = prog[i] - color;
                if (move <= 0) {
                        move += 6;
                }
                pos += move;
                color = prog[i];
        }

        printf("Part 1: Dist = %d\n\n", pos);
}

void part2(struct input *input) {
        int progLen = input->progLen;
        int *prog = input->prog;

        int numColors[6] = {0};
        for (int i = 0; i < progLen; i++) {
                numColors[prog[i]]++;
        }

        int dist = 0;
        int prevColor = 0;
        for (int i = 6; i > 0; i--) {
                int color = i % 6;
                if (numColors[color] <= 0) { continue; }

                int move = color - prevColor;
                if (move <= 0) {
                        move += 6;
                }
                dist += move;
                dist += 6 * (numColors[color] - 1);
                prevColor = color;
        }

        printf("Part 2: Dist = %d\n", dist);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;

        input.progLen = strlen(str);
        input.prog = malloc(input.progLen * sizeof(int));
        for (int i = 0; i < input.progLen; i++) {
                switch (str[i]) {
                case 'r':
                        input.prog[i] = 0;
                        break;
                case 'o':
                        input.prog[i] = 1;
                        break;
                case 'y':
                        input.prog[i] = 2;
                        break;
                case 'g':
                        input.prog[i] = 3;
                        break;
                case 'b':
                        input.prog[i] = 4;
                        break;
                case 'v':
                        input.prog[i] = 5;
                        break;
                }
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day02.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day02.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day02.txt";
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


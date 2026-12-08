/*************************************************
 *File----------src/2015/Day25.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 08, 2026 16:26:22 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024
#define INITIAL_CODE 20151125

struct input {
        ivec2 pos;
};

void part1(struct input *input) {
        ivec2 codePos = input->pos;
        // Convert to zero indexed
        codePos.x--;
        codePos.y--;

        ivec2 pos = {{0, 1}};
        u64 code = INITIAL_CODE;
        for (;;) {
                code = (code * 252533) % 33554393;
                // printf("(%d, %d): %lu\n", pos.x, pos.y, code);
                if (ivec2Eq(pos, codePos)) {
                        break;
                }

                if (pos.y == 0) {
                        pos.y = pos.x + 1;
                        pos.x = 0;
                } else {
                        pos.x++;
                        pos.y--;
                }
        }

        printf("Part 1: Code = %lu\n\n", code);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;
        input.pos.y = strtol(strtok(str + 80, ", "), NULL, 10);
        strtok(NULL, " ");
        input.pos.x = strtol(strtok(NULL, "."), NULL, 10);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day25.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day25.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day25.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        }
        // llist_print(ll, printInput);

        struct input input = parseInput(ll);
        llist_free(ll);
        clock_t parse = clock();
        part1(&input);
        clock_t pt1 = clock();
        clock_t end = clock();

        double parseTime = ((double)(parse - begin) / CLOCKS_PER_SEC) * 1000;
        double pt1Time = ((double)(pt1 - parse) / CLOCKS_PER_SEC) * 1000;
        double totalTime = ((double)(end - begin) / CLOCKS_PER_SEC) * 1000;
        printf("Execution Time (ms) - Input Parse: %f, Part1: %f, Total: %f\n", 
                        parseTime, pt1Time, totalTime);

        return 0;
}


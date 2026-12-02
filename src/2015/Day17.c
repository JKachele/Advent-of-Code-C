/*************************************************
 *File----------src/2015/Day17.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 02, 2026 12:31:45 EST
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
        int numContainers;
        int *containers;
};

static int VOLUME = 150;

bool isValid(int numContainers, int containers[], uint mask) {
        int volume = 0;
        for (int i = 0; i < numContainers; i++) {
                if ((mask & (1 << i)) != 0) {
                        volume += containers[i];
                }
        }
        return volume == VOLUME;
}

int getHammingWeight(int v) {
        // Computer wizardry
        v = v - ((v>>1) & 0x55555555);
        v = (v & 0x33333333) + ((v>>2) & 0x33333333);
        return (((v + (v>>4)) & 0x0F0F0F0F) * 0x01010101) >> 24;
}

void part1(struct input *input) {
        int numContainers = input->numContainers;
        int *containers = input->containers;

        // Brute-force
        uint numCombonations = 1 << numContainers;
        uint numValid = 0;
        for (uint i = 0; i < numCombonations; i++) {
                if (isValid(numContainers, containers, i)) {
                        numValid++;
                }
        }

        printf("Part 1: Valid Combinations = %d\n\n", numValid);
}

void part2(struct input *input) {
        int numContainers = input->numContainers;
        int *containers = input->containers;

        // Brute-force
        uint numCombonations = 1 << numContainers;
        uint minContainers = numContainers;
        uint numValid = 0;
        for (uint i = 0; i < numCombonations; i++) {
                uint hamWeight = getHammingWeight(i);
                if (hamWeight > minContainers) { continue; }

                if (isValid(numContainers, containers, i)) {
                        if (hamWeight == minContainers) {
                                numValid++;
                        } else {
                                minContainers = hamWeight;
                                numValid = 1;
                        }
                }
        }

        printf("Part 2: Valid Combinations = %d\n", numValid);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numContainers = ll->length;
        input.containers = malloc(input.numContainers * sizeof(int));

        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                input.containers[i++] = strtol(str, NULL, 10);
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day17.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day17.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
                VOLUME = 25;
        } else {
                char *file = "assets/inputs/2015/Day17.txt";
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


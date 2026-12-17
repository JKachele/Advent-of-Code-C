/*************************************************
 *File----------src/2026/Day01.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 07:55:56 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/linkedlist.h"
#include "../util/inputFile.h"
#include "../util/util.h"
#include "../util/vector.h"
#include "../util/talist.h"

#define INPUT_BUFFER_SIZE 1024

struct input {
        int numIds;
        int *ids;
        int largestId;
};

void part1_2(struct input *input) {
        int numIds = input->numIds;
        int *ids = input->ids;
        int largestId = input->largestId;

        int idTypes = largestId + 1;
        int idCount[idTypes];
        for (int i = 0; i < idTypes; i++) { idCount[i] = 0; }

        for (int i = 0; i < numIds; i++) {
                idCount[ids[i]]++;
        }

        int common[3] = {0};
        int count[3] = {0};
        for (int i = 0; i < idTypes; i++) {
                if (idCount[i] > count[0]) {
                        count[2] = count[1];
                        count[1] = count[0];
                        count[0] = idCount[i];
                        common[2] = common[1];
                        common[1] = common[0];
                        common[0] = i;
                } else if (idCount[i] > count[1]) {
                        count[2] = count[1];
                        count[1] = idCount[i];
                        common[2] = common[1];
                        common[1] = i;
                } else if (idCount[i] > count[2]) {
                        count[2] = idCount[i];
                        common[2] = i;
                }
        }
        int ans = common[0] * common[1] * common[2];

        printf("Part 1: %d\n\n", ans);

        count[0] = numIds;
        count[1] = numIds;
        count[2] = numIds;
        for (int i = 0; i < idTypes; i++) {
                if (idCount[i] == 0) { continue; }
                if (idCount[i] < count[0]) {
                        count[2] = count[1];
                        count[1] = count[0];
                        count[0] = idCount[i];
                        common[2] = common[1];
                        common[1] = common[0];
                        common[0] = i;
                } else if (idCount[i] < count[1]) {
                        count[2] = count[1];
                        count[1] = idCount[i];
                        common[2] = common[1];
                        common[1] = i;
                } else if (idCount[i] < count[2]) {
                        count[2] = idCount[i];
                        common[2] = i;
                }
        }
        ans = common[0] * common[1] * common[2];

        printf("Part 2: %d\n", ans);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        int numIds = ll->length;
        input.numIds = numIds;
        input.ids = malloc(numIds * sizeof(int));

        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                int id = strtol(str, NULL, 10);
                if (id > input.largestId) {
                        input.largestId = id;
                }
                input.ids[i++] = id;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day01.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day01.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day01.txt";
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


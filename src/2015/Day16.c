/*************************************************
 *File----------src/2015/Day16.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 02, 2026 11:57:31 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024
#define NUM_AUNTS 500
#define NUM_COMPOUNDS 10

enum compound {
        CHILDREN,
        CATS,
        SAMOYEDS,
        POMERANIANS,
        AKITAS,
        VIZSLAS,
        GOLDFISH,
        TREES,
        CARS,
        PERFUMES
};

struct aunt{
        int number;
        bool valid;
        union {
                int compounds[10];
                struct {
                        int children;
                        int cats;
                        int samoyeds;
                        int pomeranians;
                        int akitas;
                        int vizslas;
                        int goldfish;
                        int trees;
                        int cars;
                        int perfumes;
                };
        };
};

struct input {
        struct aunt aunts[NUM_AUNTS];
};

const char *COMP_NAMES[10] = {
        "children",
        "cats",
        "samoyeds",
        "pomeranians",
        "akitas",
        "vizslas",
        "goldfish",
        "trees",
        "cars",
        "perfumes"
};

const struct aunt DETECTION = {
        .children = 3,
        .cats = 7,
        .samoyeds = 2,
        .pomeranians = 3,
        .akitas = 0,
        .vizslas = 0,
        .goldfish = 5,
        .trees = 3,
        .cars = 2,
        .perfumes = 1
};

void part1(struct input *input) {
        struct aunt *aunts = input->aunts;

        // Find aunt that matches detection
        int validAunt = 0;
        for (int i = 0; i < NUM_AUNTS; i++) {
                for (int j = 0; j < NUM_COMPOUNDS; j++) {
                        if (aunts[i].compounds[j] != -1 &&
                                        DETECTION.compounds[j] != aunts[i].compounds[j]) {
                                aunts[i].valid = false;
                                break;
                        }
                }
                if (aunts[i].valid) {
                        validAunt = aunts[i].number;
                        break;
                }
        }

        printf("Part 1: Aunt Sue Number = %d\n\n", validAunt);
}

void part2(struct input *input) {
        struct aunt *aunts = input->aunts;

        // Find aunt that matches detection
        int validAunt = 0;
        for (int i = 0; i < NUM_AUNTS; i++) {
                for (int j = 0; j < NUM_COMPOUNDS; j++) {
                        int auntValue = aunts[i].compounds[j];
                        if (auntValue == -1) { continue; }

                        if (j == CATS || j == TREES) {
                                if (auntValue <= DETECTION.compounds[j]) {
                                        aunts[i].valid = false;
                                        break;
                                }
                        } else if (j == POMERANIANS || j == GOLDFISH) {
                                if (auntValue >= DETECTION.compounds[j]) {
                                        aunts[i].valid = false;
                                        break;
                                }
                        } else {
                                if (auntValue != DETECTION.compounds[j]) {
                                        aunts[i].valid = false;
                                        break;
                                }
                        }
                }
                if (aunts[i].valid) {
                        validAunt = aunts[i].number;
                        break;
                }
        }

        printf("Part 2: Aunt Sue Number = %d\n", validAunt);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                struct aunt aunt;
                aunt.valid = true;
                for (int i = 0; i < NUM_COMPOUNDS; i++) {
                        aunt.compounds[i] = -1; // -1 is unknown
                }

                char *tok = strtok(str, ":");
                aunt.number = strtol(tok+4, NULL, 10);

                tok = strtok(NULL, ":");
                while (tok != NULL) {
                        int compound = -1;
                        for (int i = 0; i < NUM_COMPOUNDS; i++) {
                                if (strcmp(tok+1, COMP_NAMES[i]) == 0) {
                                        compound = i;
                                        break;
                                }
                        }
                        aunt.compounds[compound] = strtol(strtok(NULL, ","), NULL, 10);
                        tok = strtok(NULL, ":");
                }
                input.aunts[i++] = aunt;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day16.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day16.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day16.txt";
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


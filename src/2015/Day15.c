/*************************************************
 *File----------src/2015/Day15.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 15:04:38 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024
#define RECIPE_SIZE 100

enum property {
        CAPACITY,
        DURABILITY,
        FLAVOR,
        TEXTURE,
        CALORIES
};

union ingredient {
        int properties[5];
        struct {
                int capacity;
                int durability;
                int flavor;
                int texture;
                int calories;
        };
};

struct input {
        int numIngr;
        union ingredient *ingrs;
};

bool barAtMax(int barIndex, int pos) {
        return (pos == RECIPE_SIZE + barIndex);
}

int recipeScore(int numIngr, union ingredient ingrs[], int ingrCount[], int numCalories) {
        union ingredient sums = {0};
        for (int i = 0; i < numIngr; i++) {
                for (int j = 0; j < 5; j++) {
                        sums.properties[j] += ingrs[i].properties[j] * ingrCount[i];
                }
        }

        // If counting calories and calories are not the required number, return 0
        if (numCalories != 0 && sums.calories != numCalories) {
                return 0;
        }

        int score = 1;
        for (int i = 0; i < 4; i++) {
                if (sums.properties[i] <= 0) {
                        score = 0;
                        break;
                } else {
                        score *= sums.properties[i];
                }
        }
        return score;
}

int starsAndBars(int numIngr, union ingredient ingrs[], int numCalories) {
        // 100 stars and (numIngr - 1) bars
        int numBars = numIngr - 1;
        const int MaxIndex = (RECIPE_SIZE + numBars) - 1;
        int bars[numBars];
        for (int i = 0; i < numBars; i++) { bars[i] = i; }
        int ingrCount[numIngr];

        int maxScore = 0;
        int maxCount[numIngr];
        for (;;) {
                // Count ingredients using the spaces between bars
                ingrCount[0] = bars[0];
                for (int i = 1; i < numBars; i++) {
                        ingrCount[i] = bars[i] - bars[i-1] - 1;
                }
                ingrCount[numIngr-1] = MaxIndex - bars[numBars-1];

                // Get recipe score
                int score = recipeScore(numIngr, ingrs, ingrCount, numCalories);
                if (score > maxScore) {
                        maxScore = score;
                        for (int i = 0; i < numIngr; i++) {
                                maxCount[i] = ingrCount[i];
                        }
                }

                // Move bars from right to left
                bool barMoved = false;
                for (int i = numBars-1; i >= 0; i--) {
                        if (barAtMax(i, bars[i])) { continue; }
                        // Move bar
                        bars[i]++;
                        barMoved = true;
                        // Move all bars to the right next to this one
                        for (int j = i+1; j < numBars; j++) {
                                bars[j] = bars[j-1] + 1;
                        }
                        break;
                }
                // If no bar can be moved, all combinations have been tested
                if (!barMoved) {
                        break;
                }
        }
        for (int i = 0; i < numIngr; i++) {
                printf("%d: %d\n", i, maxCount[i]);
        }
        return maxScore;
}

void part1(struct input *input) {
        int numIngr = input->numIngr;
        union ingredient *ingrs = input->ingrs;

        // Stars and bars theorem
        int maxScore = starsAndBars(numIngr, ingrs, 0);

        printf("Part 1: Highest Score = %d\n\n", maxScore);
}

void part2(struct input *input) {
        int numIngr = input->numIngr;
        union ingredient *ingrs = input->ingrs;

        int maxScore = starsAndBars(numIngr, ingrs, 500);

        printf("Part 2: Highest Score = %d\n", maxScore);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numIngr = ll->length;
        input.ingrs = malloc(input.numIngr * sizeof(union ingredient));

        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                union ingredient ingr = {0};

                strtok(str, " ");
                for (int i = 0; i < 5; i++) {
                        strtok(NULL, " ");
                        ingr.properties[i] = strtol(strtok(NULL, ", "), NULL, 10);
                }

                input.ingrs[i++] = ingr;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day15.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day15.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day15.txt";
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


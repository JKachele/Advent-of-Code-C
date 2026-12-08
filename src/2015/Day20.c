/*************************************************
 *File----------src/2015/Day20.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Friday Dec 04, 2026 09:12:46 EST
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
        int target;
};

int factorSum(int n) {
        int sum = n + 1;
        for (int i = 2; i * i <= n; i++) {
                if (n % i == 0) {
                        sum += i;
                        sum += n / i;
                }
        }
        return sum;
}

int modifiedFactorSum(int n) {
        int sum = 0;
        for (int i = 1; i * i <= n; i++) {
                if (n % i == 0) {
                        int fact2 = n / i;
                        if (fact2 <= 50) {
                                sum += i;
                        }
                        if (i <= 50) {
                                sum += fact2;
                        }
                }
        }
        return sum;
}

void part1(struct input *input) {
        int target = input->target;

        int house = 1;
        for (;;) {
                int presents = 10 * factorSum(house);
                if (presents >= target) {
                        break;
                }
                house++;
        }

        printf("Part 1: House = %d\n\n", house);
}

void part2(struct input *input) {
        int target = input->target;

        int house = 1;
        for (;;) {
                int presents = 11 * modifiedFactorSum(house);
                if (presents >= target) {
                        break;
                }
                house++;
        }

        printf("Part 2: House = %d\n", house);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;
        input.target = strtol(str, NULL, 10);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day20.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day20.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day20.txt";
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


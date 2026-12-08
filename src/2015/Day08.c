/*************************************************
 *File----------src/2015/Day08.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 10:03:08 EST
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
        int numStr;
        char **strs;
};

void part1(struct input *input) {
        int numStr = input->numStr;
        char **strs = input->strs;
        
        int numChars = 0;
        int numMemChars = 0;
        for (int i = 0; i < numStr; i++) {
                char *str = strs[i];
                int len = strlen(str);
                numChars += len;
                int memLen = 0;
                for (int j = 1; j < len-1; j++) {
                        if (str[j] == '\\') {
                                j++;
                                if (str[j] == 'x') {
                                        j += 2;
                                }
                        }
                        memLen++;
                }
                numMemChars += memLen;
        }

        int memDiff = numChars - numMemChars;

        printf("Part 1: Memory Difference = %d\n\n", memDiff);
}

void part2(struct input *input) {
        int numStr = input->numStr;
        char **strs = input->strs;
        
        int numChars = 0;
        int numExpChars = 0;
        for (int i = 0; i < numStr; i++) {
                char *str = strs[i];
                int len = strlen(str);
                numChars += len;
                int expLen = 2;
                for (int j = 0; j < len; j++) {
                        expLen++;
                        if (str[j] == '\\' || str[j] == '"') {
                                expLen++;
                        }
                }
                numExpChars += expLen;
        }

        int ExpDiff = numExpChars - numChars;

        printf("Part 2: Expanded Difference = %d\n", ExpDiff);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        int numStr = ll->length;
        input.numStr = numStr;
        input.strs = malloc(numStr * sizeof(char*));

        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                input.strs[i] = malloc(strlen(str) + 1);
                strcpy(input.strs[i], str);
                i++;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day08.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day08.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day08.txt";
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


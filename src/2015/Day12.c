/*************************************************
 *File----------src/2015/Day12.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 12:56:16 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 65536

enum type {
        INT,
        STR,
        OBJ,
        ARR
};

struct item {
        void *value;
        enum type type;
};

// Objects and arrays will be the same since we dont care about property keys in objects
typedef tal(struct item) talitem;

struct input {
        char *json;
};

int findObjValue(char *jsonStr, int *index) {
        for (int i = *index; i < (int)strlen(jsonStr); i++) {
                if (jsonStr[i] == ':') {
                        return i+1;
                }
        }
        return 0;
}

char* parseStr(char *json, int *index) {
        int len = 0;
        (*index)++;
        int i = *index;
        while (json[i] != '"') {
                len++;
                i++;
        }

        char *str = malloc(len + 1);
        str[len] = '\0';
        strncpy(str, json + *index, len);

        *index += len + 1;
        return str;
}

int* parseInt(char *json, int *index) {
        int *num = malloc(sizeof(int));
        *num = 0;
        bool isNeg = false;
        if (json[*index] == '-') {
                isNeg = true;
                (*index)++;
        }

        while (isDigit(json[*index])) {
                *num *= 10;
                *num += json[*index] - '0';
                (*index)++;
        }

        if (isNeg) {
                *num *= -1;
        }

        return num;
}

void parseJson(talitem *items, char *json, int *index, bool isObj) {
        for (;;) {
                struct item item;
                if (isObj) {
                        *index = findObjValue(json, index);
                }

                if (json[*index] == '"') {
                        item.type = STR;
                        item.value = parseStr(json, index);
                } else if (json[*index] == '{' || json[*index] == '[') {
                        item.type = (json[*index] == '{') ? OBJ : ARR;
                        talitem *newItems = malloc(sizeof(talitem));
                        *newItems = (talitem)tal_init();
                        (*index)++;
                        parseJson(newItems, json, index, item.type == OBJ);
                        item.value = newItems;
                } else {
                        item.type = INT;
                        item.value = parseInt(json, index);
                }
                tal_add(*items, item);

                char c = json[*index];
                (*index)++;
                if (c == ']' || c == '}') {
                        return;
                }
        }
}

int objSum(talitem *items, bool isObj) {
        int sum = 0;
        tal_for(*items, i) {
                struct item item = items->array[i];
                if (item.type == INT) {
                        sum += *(int*)item.value;
                } else if (item.type == STR) {
                        char *str = (char*)item.value;
                        if (!isObj) {
                                continue;
                        }
                        if (strcmp(str, "red") == 0) {
                                return 0;
                        }
                } else {
                        talitem *childItems = (talitem*)item.value;
                        sum += objSum(childItems, item.type == OBJ);
                }
        }

        return sum;
}

void part1(struct input *input) {
        char *json = malloc(strlen(input->json) + 1);
        strcpy(json, input->json);

        int sum = 0;
        char *tok = strtok(json, "[]{}:,");
        while (tok != NULL) {
                if (tok[0] != '"') {
                        sum += strtol(tok, NULL, 10);
                }
                tok = strtok(NULL, "[]{}:,");
        }

        printf("Part 1: Sum = %d\n\n", sum);
}

void part2(struct input *input) {
        char *jsonStr = malloc(strlen(input->json) + 1);
        strcpy(jsonStr, input->json);

        talitem json = tal_init();
        bool isObj = (jsonStr[0] == '{');
        int index = 1;
        parseJson(&json, jsonStr, &index, isObj);

        int sum = objSum(&json, isObj);

        printf("Part 2: Sum = %d\n", sum);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;
        input.json = malloc(strlen(str) + 1);
        strcpy(input.json, str);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day12.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day12.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day12.txt";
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


/*************************************************
 *File----------src/2026/Day05.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Monday Dec 07, 2026 08:27:22 EST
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

enum buttonType {
        APPEND,
        MUL,
        DIV,
        REPLACE,
        OCTAL,
        BACK
};

typedef struct button {
        enum buttonType type;
        int num;
        int num2;
} button;

struct input {
        int numButtons;
        button *buttons;
};

int replaceDigits(int num, int oldDigit, int newDigit) {
        if (num == 0) {
                return (oldDigit == 0) ? newDigit : 0;
        }

        int result = 0;
        int mult = 1;

        while (num > 0) {
                int digit = num % 10;
                if (digit == oldDigit) {
                        digit = newDigit;
                }
                result += digit * mult;
                mult *= 10;
                num /= 10;
        }

        return result;
}

int toOctal(int num) {
        if (num == 0) {
                return 0;
        }

        int result = 0;
        int mult = 1;

        while (num > 0) {
                int oct = num & 7;
                result += oct * mult;
                mult *= 10;
                num >>= 3;
        }

        return result;
}

void findUniqueInputs(int numButtons, button buttons[], talint *inputs, int curInput, int depth) {
        if (depth > 3) {
                return;
        }

        int newInput;
        for (int i = 0; i < numButtons; i++) {
                button b = buttons[i];
                switch (b.type) {
                case APPEND:
                        newInput = (curInput * 10) + b.num;
                        break;
                case MUL:
                        newInput = curInput * b.num;
                        break;
                case DIV:
                        newInput = curInput / b.num;
                        break;
                case REPLACE:
                        newInput = replaceDigits(curInput, b.num, b.num2);
                        break;
                case OCTAL:
                        newInput = toOctal(curInput);
                        break;
                case BACK:
                        newInput = curInput / 10;
                        break;
                }
                tal_add_unique(*inputs, newInput);
                findUniqueInputs(numButtons, buttons, inputs, newInput, depth+1);
        }
}

void findAllUniqueInputs(int numButtons, button buttons[], bool inputs[], int curInput) {
        int newInput;
        for (int i = 0; i < numButtons; i++) {
                button b = buttons[i];
                switch (b.type) {
                case APPEND:
                        newInput = (curInput * 10) + b.num;
                        break;
                case MUL:
                        newInput = curInput * b.num;
                        break;
                case DIV:
                        newInput = curInput / b.num;
                        break;
                case REPLACE:
                        newInput = replaceDigits(curInput, b.num, b.num2);
                        break;
                case OCTAL:
                        newInput = toOctal(curInput);
                        break;
                case BACK:
                        newInput = curInput / 10;
                        break;
                }
                if (newInput >= 10000) { continue; }
                if (!inputs[newInput]) {
                        inputs[newInput] = true;
                        findAllUniqueInputs(numButtons, buttons, inputs, newInput);
                }
        }
}

void part1(struct input *input) {
        int numButtons = input->numButtons;
        button *buttons = input->buttons;

        talint inputs = tal_init();
        findUniqueInputs(numButtons, buttons, &inputs, 0, 1);

        int inputSum = 0;
        tal_for(inputs, i) {
                // printf("%d\n", inputs.array[i]);
                inputSum += inputs.array[i];
        }

        printf("Part 1: Sum = %d\n\n", inputSum);
}

void part2(struct input *input) {
        int numButtons = input->numButtons;
        button *buttons = input->buttons;

        bool *inputs = calloc(10000, sizeof(bool));
        findAllUniqueInputs(numButtons, buttons, inputs, 0);

        u64 inputSum = 0;
        for (int i = 0; i < 10000; i++) {
                if (inputs[i]) {
                        inputSum += i;
                }
        }

        printf("Part 2: Sum = %lu\n", inputSum);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;
        int numWords = wordCount(str);
        char *words[numWords];
        splitLine(str, words, numWords);

        input.numButtons = numWords;
        input.buttons = calloc(numWords, sizeof(struct button));

        for (int i = 0; i < numWords; i++) {
                if (isDigit(words[i][1])) {
                        if (strlen(words[i]) > 3) {
                                input.buttons[i].type = REPLACE;
                                input.buttons[i].num = words[i][1] - '0';
                                input.buttons[i].num2 = words[i][4] - '0';
                        } else {
                                input.buttons[i].type = APPEND;
                                input.buttons[i].num = words[i][1] - '0';
                        }
                } else if (words[i][1] == '*') {
                        input.buttons[i].type = MUL;
                        input.buttons[i].num = words[i][2] - '0';
                } else if (words[i][1] == '/') {
                        input.buttons[i].type = DIV;
                        input.buttons[i].num = words[i][2] - '0';
                } else if (words[i][1] == 'o') {
                        input.buttons[i].type = OCTAL;
                } else if (words[i][1] == 'b') {
                        input.buttons[i].type = BACK;
                }
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day05.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day05.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day05.txt";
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


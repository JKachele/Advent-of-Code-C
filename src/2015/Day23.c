/*************************************************
 *File----------src/2015/Day23.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 08, 2026 11:41:31 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

enum opcode {
        HLF,
        TPL,
        INC,
        JMP,
        JIE,
        JIO
};

struct instruction {
        enum opcode opp;
        u8 reg;
        int offset;
};

struct input {
        int numInstr;
        struct instruction *instrs;
};

void runProg(int numInstr, struct instruction instrs[], u64 regs[]) {
        int pc = 0;
        while (pc >= 0 && pc < numInstr) {
                struct instruction instr = instrs[pc];
                switch (instr.opp) {
                case HLF:
                        regs[instr.reg] /= 2;
                        pc++;
                        break;
                case TPL:
                        regs[instr.reg] *= 3;
                        pc++;
                        break;
                case INC:
                        regs[instr.reg]++;
                        pc++;
                        break;
                case JMP:
                        pc += instr.offset;
                        break;
                case JIE:
                        if ((regs[instr.reg] & 1) == 0) {
                                pc += instr.offset;
                        } else {
                                pc++;
                        }
                        break;
                case JIO:
                        if (regs[instr.reg] == 1) {
                                pc += instr.offset;
                        } else {
                                pc++;
                        }
                        break;
                }
        }
}

void part1(struct input *input) {
        int numInstr = input->numInstr;
        struct instruction *instrs = input->instrs;

        u64 regs[2] = {0};
        runProg(numInstr, instrs, regs);

        printf("Part 1: Register B = %lu\n\n", regs[1]);
}

void part2(struct input *input) {
        int numInstr = input->numInstr;
        struct instruction *instrs = input->instrs;

        u64 regs[2] = {1, 0};
        runProg(numInstr, instrs, regs);

        printf("Part 2: Register B = %lu\n", regs[1]);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numInstr = ll->length;
        input.instrs = malloc(input.numInstr * sizeof(struct instruction));

        llNode *cur = ll->head;
        for (int i = 0; i < ll->length; i++) {
                char *str = (char*)cur->data;
                struct instruction instr = {0};

                char *opp = strtok(str, " ");
                if (opp[0] == 'h') {
                        instr.opp = HLF;
                } else if (opp[0] == 't') {
                        instr.opp = TPL;
                } else if (opp[0] == 'i') {
                        instr.opp = INC;
                } else { // if (opp[0] == 'j')
                        if (opp[2] == 'p') {
                                instr.opp = JMP;
                        } else if (opp[2] == 'e') {
                                instr.opp = JIE;
                        } else { // if (opp[2] == 'o')
                                instr.opp = JIO;
                        }
                }

                char *arg = strtok(NULL, " ");
                if (instr.opp == JMP) {
                        instr.offset = strtol(arg, NULL, 10);
                } else {
                        instr.reg = arg[0] - 'a';
                }
                
                if (instr.opp == JIE || instr.opp == JIO) {
                        arg = strtok(NULL, "");
                        instr.offset = strtol(arg, NULL, 10);
                }

                input.instrs[i] = instr;
                cur = cur->next;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day23.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day23.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day23.txt";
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


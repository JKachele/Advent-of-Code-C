/*************************************************
 *File----------src/2026/Day11.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 16, 2026 12:57:25 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

typedef tal(lvec2) tallvec2;

struct range {
        int64 low;
        int64 high;
        int64 count;
};
typedef tal(struct range) talrange;

struct instruction {
        bool add;
        int64 num;
        u8 condition; // 0: no condition, 1: if acc > condNum, 2: if acc < condNum
        int64 condNum;
};

struct input {
        int numInstr;
        struct instruction *instrs;
};

static const int64 TARGET = 2026;

int64 min(int64 a, int64 b) {
        return (a < b) ? a : b;
}

int64 max(int64 a, int64 b) {
        return (a > b) ? a : b;
}

struct range moveRange(struct instruction instr, struct range range) {
        if (!instr.add) {
                struct range inv;
                if (range.low == INT64_MIN) {
                        inv.high = INT64_MAX;
                } else {
                        inv.high = -range.low;
                }
                if (range.high == INT64_MAX) {
                        inv.low = INT64_MIN;
                } else {
                        inv.low = -range.high;
                }
                inv.count = range.count;
                range = inv;
        }

        if (range.low != INT64_MIN) {
                range.low += instr.num;
        }
        if (range.high != INT64_MAX) {
                range.high += instr.num;
        }
        return range;
}

void addCount(tallvec2 *counts, int64 id, int64 count) {
        int low = 0;
        int high = counts->length-1;
        while (low <= high) {
                int mid = (low + high) / 2;
                lvec2 *cur = &counts->array[mid];
                if (cur->a == id) {
                        cur->b += count;
                        return;
                } else if (cur->a < id) {
                        low = mid + 1;
                } else { // if (cur->a > id)
                        high = mid - 1;
                }
        }
        lvec2 new = {{id, count}};
        tal_insert(*counts, low, new);
}

void combineRanges(talrange *ranges) {
        tallvec2 counts = tal_init();
        tal_for(*ranges, i) {
                struct range range = ranges->array[i];
                if (range.low > range.high) { continue; }
                addCount(&counts, range.low, range.count);
                int64 high = (range.high == INT64_MAX) ? INT64_MAX : range.high + 1;
                addCount(&counts, high, -range.count);
        }
        ranges->length = 0;     // Effectivly erases the array

        int64 start = 0;
        int64 count = 0;
        tal_for(counts, i) {
                lvec2 cur = counts.array[i];
                if (count != 0) {
                        int64 high = (cur.a == INT64_MAX) ? INT64_MAX : cur.a - 1;
                        struct range new = {start, high, count};
                        tal_add(*ranges, new);
                }
                start = cur.a;
                count += cur.b;
        }
}

void part1(struct input *input) {
        int numInstr = input->numInstr;
        struct instruction *instrs = input->instrs;

        int64 acc = TARGET;
        for (int i = 0; i < numInstr; i++) {
                struct instruction instr = instrs[i];
                if (instr.condition == 1 && acc <= instr.condNum) { continue; }
                if (instr.condition == 2 && acc >= instr.condNum) { continue; }

                if (instr.add) {
                        acc += instr.num;
                } else {
                        acc = instr.num - acc;
                }
        }

        printf("Part 1: acc = %ld\n\n", acc);
}

void part2(struct input *input) {
        int numInstr = input->numInstr;
        struct instruction *instrs = input->instrs;

        talrange ranges = tal_init();
        struct range initRange = {INT64_MIN, INT64_MAX, 1};
        tal_add(ranges, initRange);
        for (int i = 0; i < numInstr; i++) {
                struct instruction instr = instrs[i];
                int numRanges = ranges.length;
                for (int j = 0; j < numRanges; j++) {
                        struct range range = ranges.array[j];
                        if (instr.condition == 0) {
                                // Move range
                                range = moveRange(instr, range);
                                ranges.array[j] = range;
                        } else if (instr.condition == 1) {
                                // Split range and move the valid range
                                struct range valid = {max(instr.condNum+1, range.low), range.high,
                                        range.count};
                                struct range invalid = {range.low, min(instr.condNum, range.high),
                                        range.count};
                                valid = moveRange(instr, valid);
                                ranges.array[j] = valid;
                                tal_add(ranges, invalid);
                        } else { // if (instr.condition == 1)
                                // Split range and move the valid range
                                struct range valid = {range.low, min(instr.condNum-1, range.high),
                                        range.count};
                                struct range invalid = {max(instr.condNum, range.low), range.high,
                                        range.count};
                                valid = moveRange(instr, valid);
                                ranges.array[j] = valid;
                                tal_add(ranges, invalid);
                        }
                }
                combineRanges(&ranges);
        }

        int64 numIds = 0;
        tal_for(ranges, i) {
                struct range r = ranges.array[i];
                if (r.low <= TARGET && r.high >= TARGET) {
                        numIds += r.count;
                }
        }

        printf("Part 2: Num Ids = %ld\n", numIds);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numInstr = ll->length;
        input.instrs = malloc(input.numInstr * sizeof(struct instruction));

        llNode *cur = ll->head;
        for (int i = 0; i < ll->length; i++) {
                char *str = (char*)cur->data;
                int numWords = wordCount(str);
                char *words[numWords];
                splitLine(str, words, numWords);

                struct instruction instr = {0};

                if (words[3][0] == '+') {
                        instr.add = true;
                        instr.num = strtol(words[4], NULL, 10);
                } else {
                        instr.add = false;
                        instr.num = strtol(words[2], NULL, 10);
                }

                if (numWords > 5) {
                        if (words[7][0] == '>') {
                                instr.condition = 1;
                        } else {
                                instr.condition = 2;
                        }
                        instr.condNum = strtol(words[8], NULL, 10);
                }

                input.instrs[i] = instr;
                cur = cur->next;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day11.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day11.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day11.txt";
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


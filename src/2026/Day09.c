/*************************************************
 *File----------src/2026/Day09.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 09, 2026 09:27:40 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

enum type {
        OBS,
        DMG,
        VERT,
        HORIZ,
        DR,
        DL,
        UR,
        UL
};
const char TYPE_CHARS[8] = {'#', '.', '|', '-', 'F', '7', 'L', 'J'};
const u64 PRINT_TIMES[8] = { 0,   0,   2,   3,   5,   7,   11,  13};

enum direction {
        UP,
        RIGHT,
        DOWN,
        LEFT
};

struct trace {
        enum type type;
        int8 restrictions[4];     // URDL, 1: Must, 0: May, -1: cannot
        int numMust;
        int numCant;
};
const int8 TRACE_RESTRICTIONS[8][4] = {
        {-1, -1, -1, -1},
        { 0,  0,  0,  0},
        { 1, -1,  1, -1},
        {-1,  1, -1,  1},
        {-1,  1,  1, -1},
        {-1, -1,  1,  1},
        { 1,  1, -1, -1},
        { 1, -1, -1,  1}
};

struct input {
        ivec2 size;
        struct trace **pcb;
        int numTraces;
};

const ivec2 DIRS[4] = {{{0, -1}}, {{1, 0}}, {{0, 1}}, {{-1, 0}}};

void printPCB(ivec2 size, struct trace pcb[][size.x]) {
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        printf("%c", TYPE_CHARS[pcb[y][x].type]);
                }
                printf("\n");
        }
        printf("\n");
}

bool validPos(ivec2 size, ivec2 pos) {
        return ((pos.x >= 0) && (pos.y >= 0) && (pos.x < size.x) && (pos.y < size.y));
}

bool validTrace(struct trace trace, u8 type) {
        for (int i = 0; i < 4; i++) {
                if (trace.restrictions[i] == 0) { continue; }
                if (trace.restrictions[i] == 1 && TRACE_RESTRICTIONS[type][i] == -1) {
                        return false;
                }
                if (trace.restrictions[i] == -1 && TRACE_RESTRICTIONS[type][i] == 1) {
                        return false;
                }
        }
        return true;
}

void setRestrictions(ivec2 size, struct trace pcb[][size.x]) {
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        if (y == 0) {
                                pcb[y][x].restrictions[UP] = -1;
                                pcb[y][x].numCant++;
                        }
                        if (x == 0) {
                                pcb[y][x].restrictions[LEFT] = -1;
                                pcb[y][x].numCant++;
                        }
                        if (y == size.y-1) {
                                pcb[y][x].restrictions[DOWN] = -1;
                                pcb[y][x].numCant++;
                        }
                        if (x == size.x-1) {
                                pcb[y][x].restrictions[RIGHT] = -1;
                                pcb[y][x].numCant++;
                        }
                        if (pcb[y][x].type == DMG) { continue; }

                        for (int i = 0; i < 4; i++) {
                                ivec2 pos = {{x+DIRS[i].x, y+DIRS[i].y}};
                                if (!validPos(size, pos)) { continue; }
                                int res = TRACE_RESTRICTIONS[pcb[y][x].type][i];
                                if (res == 1)  { pcb[pos.y][pos.x].numMust++; }
                                if (res == -1) { pcb[pos.y][pos.x].numCant++; }
                                pcb[pos.y][pos.x].restrictions[(i+2)%4] = res;
                        }
                }
        }
}

u8 getTraceType(struct trace trace) {
        if (trace.numMust == 2) {
                if (trace.restrictions[UP] == 1) {
                        if (trace.restrictions[RIGHT] == 1) { return UR; }
                        if (trace.restrictions[DOWN] == 1) { return VERT; }
                        if (trace.restrictions[LEFT] == 1) { return UL; }
                } else if (trace.restrictions[RIGHT] == 1) {
                        if (trace.restrictions[DOWN] == 1) { return DR; }
                        if (trace.restrictions[LEFT] == 1) { return HORIZ; }
                } else {
                        return DL;
                }
        } else {
                if (trace.restrictions[UP] == -1) {
                        if (trace.restrictions[RIGHT] == -1) { return DL; }
                        if (trace.restrictions[DOWN] == -1) { return HORIZ; }
                        if (trace.restrictions[LEFT] == -1) { return DR; }
                } else if (trace.restrictions[RIGHT] == -1) {
                        if (trace.restrictions[DOWN] == -1) { return UL; }
                        if (trace.restrictions[LEFT] == -1) { return VERT; }
                } else {
                        return UR;
                }
        }
        return 255;
}

void setTrace(ivec2 size, struct trace pcb[][size.x], int x, int y, u8 type) {
        pcb[y][x].type = type;
        for (int i = 0; i < 4; i++) {
                ivec2 pos = {{x+DIRS[i].x, y+DIRS[i].y}};
                if (!validPos(size, pos)) { continue; }

                int res = TRACE_RESTRICTIONS[type][i];
                if (res == 1)  { pcb[pos.y][pos.x].numMust++; }
                if (res == -1) { pcb[pos.y][pos.x].numCant++; }
                pcb[pos.y][pos.x].restrictions[(i+2)%4] = res;
        }
}

int setTraces(ivec2 size, struct trace pcb[][size.x]) {
        int numChanged = 0;
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        if (pcb[y][x].type != DMG) { continue; }
                        if (pcb[y][x].numMust < 2 && pcb[y][x].numCant < 2) { continue; }
                        u8 type = getTraceType(pcb[y][x]);
                        setTrace(size, pcb, x, y, type);
                        numChanged++;
                }
        }
        return numChanged;
}

int loopLength(ivec2 size, struct trace pcb[][size.x], int x, int y) {
        int length = 0;
        u8 dir = 0;
        for (int i = 0; i < 4; i++) {
                if (TRACE_RESTRICTIONS[pcb[y][x].type][i] == 1) {
                        dir = i;
                        break;
                }
        }

        ivec2 pos = {{x, y}};
        for (;;) {
                length++;
                pos = ivec2Add(pos, DIRS[dir]);

                if (pos.x == x && pos.y == y) {
                        return length;
                }

                if (!validPos(size, pos)) {
                        return 0;
                }
                if (pcb[pos.y][pos.x].type == OBS || pcb[pos.y][pos.x].type == DMG) {
                        return 0;
                }

                for (int i = 0; i < 4; i++) {
                        if (i == (dir+2)%4) { continue; }
                        if (TRACE_RESTRICTIONS[pcb[pos.y][pos.x].type][i] == 1) {
                                dir = i;
                                break;
                        }
                }
        }
}

bool findLoop(ivec2 size, struct trace pcb[][size.x], int startY, int numTraces) {
        for (int y = startY; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        if (pcb[y][x].type != DMG) { continue; }

                        bool found = false;
                        for (int i = 2; i < 8; i++) {
                                if (!validTrace(pcb[y][x], i)) { continue; }
                                setTrace(size, pcb, x, y, i);
                                int loopLen = loopLength(size, pcb, x, y);
                                if (loopLen == numTraces) {
                                        return true;
                                }
                                if (loopLen != 0) {
                                        // Made loop that isnt full PCB
                                        setTrace(size, pcb, x, y, DMG);
                                        continue;
                                }

                                // Recursion
                                if (findLoop(size, pcb, y, numTraces)) {
                                        return true;
                                } else {
                                        setTrace(size, pcb, x, y, DMG);
                                }
                        }

                        return found;
                }
        }
        return false;
}

u64 getPrintTime(ivec2 size, struct trace pcb[][size.x]) {
        u64 time = 0;
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        u64 mult = 1 + (u64)y + ((u64)x * 1000);
                        time += PRINT_TIMES[pcb[y][x].type] * mult;
                }
        }
        return time;
}

void part1(struct input *input) {
        ivec2 size = input->size;
        struct trace (*pcb)[size.x] = (struct trace(*)[size.x])input->pcb;
        // printPCB(size, pcb);

        setRestrictions(size, pcb);
        int tracesSet = 0;
        do {
                tracesSet = setTraces(size, pcb);
        } while (tracesSet > 0);
        // printPCB(size, pcb);

        u64 printTime = getPrintTime(size, pcb);

        printf("Part 1: Print Time = %lu\n\n", printTime);
}

void part2(struct input *input) {
        ivec2 size = input->size;
        struct trace (*pcb)[size.x] = (struct trace(*)[size.x])input->pcb;
        int numTraces = input->numTraces;
        // printPCB(size, pcb);

        findLoop(size, pcb, 0, numTraces);
        // printPCB(size, pcb);

        u64 printTime = getPrintTime(size, pcb);
        printf("Part 2: Print Time = %lu\n", printTime);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        ivec2 size = {{getLongestLine(ll), ll->length}};
        input.size = size;
        input.pcb = calloc(size.x * size.y, sizeof(struct trace));
        struct trace (*pcb)[size.x] = (struct trace(*)[size.x])input.pcb;
        input.numTraces = size.x * size.y;

        llNode *cur = ll->head;
        for (int y = 0; y < ll->length; y++) {
                char *str = (char*)cur->data;
                for (int x = 0; x < size.x; x++) {
                        switch (str[x]) {
                        case '#':
                                pcb[y][x].type = OBS;
                                input.numTraces--;
                                break;
                        case '.':
                                pcb[y][x].type = DMG;
                                break;
                        case '|':
                                pcb[y][x].type = VERT;
                                break;
                        case '-':
                                pcb[y][x].type = HORIZ;
                                break;
                        case 'F':
                                pcb[y][x].type = DR;
                                break;
                        case '7':
                                pcb[y][x].type = DL;
                                break;
                        case 'L':
                                pcb[y][x].type = UR;
                                break;
                        case 'J':
                                pcb[y][x].type = UL;
                                break;
                        }
                }

                cur = cur->next;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day09.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day09.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day09.txt";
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


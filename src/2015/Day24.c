/*************************************************
 *File----------src/2015/Day24.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 08, 2026 14:05:09 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

typedef struct {
        u64 avail;
        u64 groups[4];
        int weights[4];
        int8 tested[4];
        int numP1;
        u64 entanglement;
} pkgstate;

struct groups {
        u64 pkgs[4];
};
typedef tal(struct groups) talgroups;

struct input {
        int numPackages;
        int *packages;
};

void printState(int numP, int pkgs[], pkgstate state) {
        for (int g = 0; g < 4; g++) {
                printf("Group %d: (", g+1);
                for (int i = 0; i < numP; i++) {
                        if (state.groups[g] & (1ULL << i)) {
                                printf("%d, ", pkgs[i]);
                        }
                }
                printf("\b\b) ");
        }
        printf("\n");
}

int intCmpRev(void *A, void *B) {
        int a = *(int*)A;
        int b = *(int*)B;
        if (a < b) { return 1; }
        if (a > b) { return -1; }
        return 0;
}

int cmpGroups(struct groups groups, pkgstate state) {
        for (int i = 0; i < 4; i++) {
                if (groups.pkgs[i] > state.groups[i]) {
                        return -1;
                } else if (groups.pkgs[i] < state.groups[i]) {
                        return 1;
                }
        }
        return 0;
}

bool checkIfVisited(talgroups *visited, pkgstate cur) {
        // Binary search
        int start = 0;
        int end = visited->length-1;
        while (start <= end) {
                int mid = (start + end) / 2;
                struct groups groups = visited->array[mid];
                int cmp = cmpGroups(groups, cur);
                if (cmp == 0) {
                        return true;
                } else if (cmp == 1) {
                        start = mid + 1;
                } else {
                        end = mid - 1;
                }
        }

        struct groups group = {{cur.groups[0], cur.groups[1], cur.groups[2], cur.groups[3]}};
        tal_insert(*visited, start, group);

        return false;
}

u64 findArangement(int numP, int pkgs[], int target, int group, pkgstate state, bool top) {
        static int minPackages = INT32_MAX;
        static u64 minEntanglement = INT32_MAX;
        static talgroups visited = tal_init();

        if (checkIfVisited(&visited, state)) {
                return 0;
        }

        if (state.avail == 0) {
                // printState(numP, pkgs, state);
                if (state.numP1 > minPackages) { return 0; }
                // state.entanglement = groupEntanglement(numP, pkgs, state.groups[0]);
                if (state.numP1 < minPackages) {
                        minPackages = state.numP1;
                        minEntanglement = state.entanglement;
                } else if (state.entanglement < minEntanglement) {
                        minEntanglement = state.entanglement;
                }
                return 0;
        }

        // If current group is at target weight, move on to the next group
        if (state.weights[group] == target) {
                group++;
        }

        for (int p = state.tested[group]; p < numP; p++) {
                // Check if package has not been used
                if ((state.avail & (1ULL << p)) == 0) { continue; }

                pkgstate new = state;

                // Remove package from avail and add to group
                new.avail &= ~(1ULL << p);
                new.groups[group] |= (1ULL << p);
                new.weights[group] += pkgs[p];
                new.tested[group] = p + 1;
                if (group == 0) {
                        new.numP1++;
                        new.entanglement *= pkgs[p];
                }

                // Check if package would make the group go over-weight
                if (new.weights[group] > target) { continue; }

                // Check if would improve current minimum packages or entanglement
                if (new.numP1 >= minPackages) { continue; }

                findArangement(numP, pkgs, target, group, new, false);
        }

        u64 entanglement = minEntanglement;
        if (top) {
                minPackages = INT32_MAX;
                minEntanglement = INT32_MAX;
                tal_destroy(visited);
        }
        return entanglement;
}

void part1(struct input *input) {
        const int NUM_GROUPS = 3;
        int numPackages = input->numPackages;
        int *packages = input->packages;
        quicksort(packages, sizeof(int), 0, numPackages-1, intCmpRev);

        int totalWeight = 0;
        for (int i = 0; i < numPackages; i++) {
                totalWeight += packages[i];
        }
        int targetWeight = totalWeight / NUM_GROUPS;

        pkgstate initialState = {0};
        initialState.avail = (1ULL << numPackages) - 1;
        initialState.entanglement = 1;

        u64 entanglement = findArangement(numPackages, packages, targetWeight,
                        0, initialState, true);

        printf("Part 1: Entanglement = %lu\n\n", entanglement);
}

void part2(struct input *input) {
        const int NUM_GROUPS = 4;
        int numPackages = input->numPackages;
        int *packages = input->packages;

        int totalWeight = 0;
        for (int i = 0; i < numPackages; i++) {
                totalWeight += packages[i];
        }
        int targetWeight = totalWeight / NUM_GROUPS;

        pkgstate initialState = {0};
        initialState.avail = (1ULL << numPackages) - 1;
        initialState.entanglement = 1;

        u64 entanglement = findArangement(numPackages, packages, targetWeight,
                        0, initialState, true);

        printf("Part 2: Entanglement = %lu\n", entanglement);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numPackages = ll->length;
        input.packages = malloc(input.numPackages * sizeof(int));

        llNode *cur = ll->head;
        for (int i = 0; i < ll->length; i++) {
                char *str = (char*)cur->data;
                input.packages[i] = strtol(str, NULL, 10);
                cur = cur->next;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day24.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day24.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day24.txt";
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


/*************************************************
 *File----------src/2015/Day13.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 14:09:23 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

struct pair {
        int people[2];
        int happiness;
};

struct input {
        int numPairs;
        int numPeople;
        struct pair *pairs;
};

int tsp(int numPeople, int dists[][numPeople], int cache[][numPeople], int mask, int cur) {
        // If all points visited, return dist to start
        if (mask == ((1 << numPeople) - 1)) {
                return dists[cur][0];
        }

        // Check cache
        if (cache[mask][cur] != INT32_MAX) {
                return cache[mask][cur];
        }

        // Visit all unvisited points
        int minDist = INT32_MAX;
        for (int i = 0; i < numPeople; i++) {
                if ((mask & (1 << i)) == 0) {
                        int dist = dists[cur][i];
                        int newMask = mask | (1 << i);
                        dist += tsp(numPeople, dists, cache, newMask, i);
                        if (dist < minDist) {
                                minDist = dist;
                        }
                }
        }
        cache[mask][cur] = minDist;
        return minDist;
}

void part1(struct input *input) {
        int numPeople = input->numPeople;
        int numPairs = input->numPairs;
        struct pair *pairs = input->pairs;

        int dists[numPeople][numPeople];
        for (int i = 0; i < numPeople; i++) {
                for (int j = 0; j < numPeople; j++) {
                        dists[i][j] = 0;
                }
        }
        for (int i = 0; i < numPairs; i++) {
                struct pair p = pairs[i];
                dists[p.people[0]][p.people[1]] -= p.happiness;
                dists[p.people[1]][p.people[0]] -= p.happiness;
        }

        int numStates = 1 << numPeople;
        int (*cache)[numPeople] = malloc(sizeof(int[numStates][numPeople]));
        for (int i = 0; i < numStates; i++) {
                for (int j = 0; j < numPeople; j++) {
                        cache[i][j] = INT32_MAX;
                }
        }

        int mask = 1;
        int maxHappiness = -tsp(numPeople, dists, cache, mask, 0);
        free(cache);

        printf("Part 1: Max Happiness = %d\n\n", maxHappiness);
}

void part2(struct input *input) {
        int numPeople = input->numPeople;
        int numPairs = input->numPairs;
        struct pair *pairs = input->pairs;

        numPeople++;
        int dists[numPeople][numPeople];
        for (int i = 0; i < numPeople; i++) {
                for (int j = 0; j < numPeople; j++) {
                        dists[i][j] = 0;
                }
        }
        for (int i = 0; i < numPairs; i++) {
                struct pair p = pairs[i];
                dists[p.people[0]][p.people[1]] -= p.happiness;
                dists[p.people[1]][p.people[0]] -= p.happiness;
        }

        int numStates = 1 << numPeople;
        int (*cache)[numPeople] = malloc(sizeof(int[numStates][numPeople]));
        for (int i = 0; i < numStates; i++) {
                for (int j = 0; j < numPeople; j++) {
                        cache[i][j] = INT32_MAX;
                }
        }

        int mask = 1;
        int maxHappiness = -tsp(numPeople, dists, cache, mask, 0);
        free(cache);

        printf("Part 2: Max Happiness = %d\n", maxHappiness);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numPairs = ll->length;
        input.pairs = malloc(input.numPairs * sizeof(struct pair));

        hashtable ht = ht_create(0, getLongestLine(ll), sizeof(int), md5_hash, str_cmp);

        int numPeople = 0;
        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;

                struct pair pair = {0};

                char *person1 = strtok(str, " ");
                ht_entry *p1Entry = ht_find(&ht, person1);
                if (p1Entry == NULL) {
                        ht_add(&ht, person1, &numPeople);
                        pair.people[0] = numPeople;
                        numPeople++;
                } else {
                        pair.people[0] = *(int*)p1Entry->item;
                }

                strtok(NULL, " ");
                char *tok = strtok(NULL, " ");
                bool lose = true;
                if (tok[0] == 'g') {
                        lose = false;
                }
                pair.happiness = strtol(strtok(NULL, " "), NULL, 10);
                if (lose) {
                        pair.happiness *= -1;
                }

                for (int i = 0; i < 6; i++) { strtok(NULL, " "); }

                char *person2 = strtok(NULL, " .");
                ht_entry *p2Entry = ht_find(&ht, person2);
                if (p2Entry == NULL) {
                        ht_add(&ht, person2, &numPeople);
                        pair.people[1] = numPeople;
                        numPeople++;
                } else {
                        pair.people[1] = *(int*)p2Entry->item;
                }

                input.pairs[i++] = pair;
        }
        input.numPeople = numPeople;

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day13.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day13.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day13.txt";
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


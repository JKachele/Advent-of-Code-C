/*************************************************
 *File----------src/2015/Day09.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 10:24:10 EST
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

struct dist {
        int points[2];
        int dist;
};

struct input {
        int numPoints;
        int numDists;
        struct dist *dists;
};

int tsp(int numPoints, int dists[][numPoints], int cache[][numPoints], int mask, int cur) {
        // If all points visited, return 0
        if (mask == ((1 << numPoints) - 1)) {
                return 0;
        }

        // Check cache
        if (cache[mask][cur] != 0) {
                return cache[mask][cur];
        }

        // Visit all unvisited points
        int minDist = INT32_MAX;
        for (int i = 0; i < numPoints; i++) {
                if ((mask & (1 << i)) == 0) {
                        int dist = dists[cur][i];
                        int newMask = mask | (1 << i);
                        dist += tsp(numPoints, dists, cache, newMask, i);
                        if (dist < minDist) {
                                minDist = dist;
                        }
                }
        }
        cache[mask][cur] = minDist;
        return minDist;
}

void part1(struct input *input) {
        int numPoints = input->numPoints;
        int numDists = input->numDists;
        struct dist *inputDists = input->dists;

        // Create dist matrix
        int dists[numPoints][numPoints];
        for (int i = 0; i < numPoints; i++) { dists[i][i] = 0; }
        for (int i = 0; i < numDists; i++) {
                struct dist d = inputDists[i];
                dists[d.points[0]][d.points[1]] = d.dist;
                dists[d.points[1]][d.points[0]] = d.dist;
        }

        int numStates = 1 << numPoints;
        int (*cache)[numPoints] = malloc(sizeof(int[numStates][numPoints]));
        for (int i = 0; i < numStates; i++) {
                for (int j = 0; j < numPoints; j++) {
                        cache[i][j] = 0;
                }
        }

        int minDist = INT32_MAX;
        for (int i = 0; i < numPoints; i++) {
                int mask = 1 << i;
                int dist = tsp(numPoints, dists, cache, mask, i);
                if (dist < minDist) {
                        minDist = dist;
                }
        }
        free(cache);

        printf("Part 1: Shortest Path = %d\n\n", minDist);
}

void part2(struct input *input) {
        int numPoints = input->numPoints;
        int numDists = input->numDists;
        struct dist *inputDists = input->dists;

        // Create dist matrix
        // Invert dists since want longest path
        int dists[numPoints][numPoints];
        for (int i = 0; i < numPoints; i++) { dists[i][i] = 0; }
        for (int i = 0; i < numDists; i++) {
                struct dist d = inputDists[i];
                dists[d.points[0]][d.points[1]] = -d.dist;
                dists[d.points[1]][d.points[0]] = -d.dist;
        }

        int numStates = 1 << numPoints;
        int (*cache)[numPoints] = malloc(sizeof(int[numStates][numPoints]));
        for (int i = 0; i < numStates; i++) {
                for (int j = 0; j < numPoints; j++) {
                        cache[i][j] = 0;
                }
        }

        int maxDist = INT32_MAX;
        for (int i = 0; i < numPoints; i++) {
                int mask = 1 << i;
                int dist = tsp(numPoints, dists, cache, mask, i);
                if (dist < maxDist) {
                        maxDist = dist;
                }
        }
        maxDist *= -1; // Invert dist back to positive
        free(cache);

        printf("Part 2: Longest Path = %d\n", maxDist);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numDists = ll->length;
        input.dists = malloc(input.numDists * sizeof(struct dist));

        hashtable ht = ht_create(0, getLongestLine(ll), sizeof(int), md5_hash, str_cmp);

        int numPoints = 0;
        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;

                char *point1 = strtok(str, " ");
                ht_entry *p1Entry = ht_find(&ht, point1);
                int p1;
                if (p1Entry == NULL) {
                        ht_add(&ht, point1, &numPoints);
                        p1 = numPoints;
                        numPoints++;
                } else {
                        p1 = *(int*)p1Entry->item;
                }

                strtok(NULL, " ");
                char *point2 = strtok(NULL, " ");
                ht_entry *p2Entry = ht_find(&ht, point2);
                int p2;
                if (p2Entry == NULL) {
                        ht_add(&ht, point2, &numPoints);
                        p2 = numPoints;
                        numPoints++;
                } else {
                        p2 = *(int*)p2Entry->item;
                }

                strtok(NULL, " ");
                input.dists[i].points[0] = p1;
                input.dists[i].points[1] = p2;
                input.dists[i].dist = strtol(strtok(NULL, ""), NULL, 10);
                i++;
        }
        input.numPoints = numPoints;
        ht_free(&ht);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day09.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day09.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day09.txt";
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


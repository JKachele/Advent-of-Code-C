/*************************************************
 *File----------src/2015/Day14.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 14:32:31 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

struct reindeer {
        int speed;
        int move;
        int rest;

        int dist;
        int moveLeft;
        int restLeft;
};

struct input {
        int numDeer;
        struct reindeer *deer;
};

static const int TIME = 2503;

void part1(struct input *input) {
        int numDeer = input->numDeer;
        struct reindeer *deer = input->deer;

        int maxDist = 0;
        for (int i = 0; i < numDeer; i++) {
                struct reindeer cur = deer[i];
                int cycleTime = cur.move + cur.rest;
                int cycleDist = cur.speed * cur.move;

                int numCycles = TIME / cycleTime;
                int dist = cycleDist * numCycles;

                int timeLeft = TIME % cycleTime;
                if (timeLeft >= cur.move) {
                        dist += cycleDist;
                } else {
                        dist += cur.speed * timeLeft;
                }

                if (dist > maxDist) {
                        maxDist = dist;
                }
        }

        printf("Part 1: Max Dist = %d\n\n", maxDist);
}

void part2(struct input *input) {
        int numDeer = input->numDeer;
        struct reindeer *deer = input->deer;

        int points[numDeer];
        for (int i = 0; i < numDeer; i++) {
                points[i] = 0;
                deer[i].moveLeft = deer[i].move;
        }

        for (int t = 0; t < TIME; t++) {
                int curMax = 0;
                int leadDeer = 0; // One-Hot
                for (int i = 0; i < numDeer; i++) {
                        if (deer[i].moveLeft > 0) {
                                deer[i].dist += deer[i].speed;
                                deer[i].moveLeft--;
                                if (deer[i].moveLeft == 0) {
                                        deer[i].restLeft = deer[i].rest;
                                }
                        } else {
                                deer[i].restLeft--;
                                if (deer[i].restLeft == 0) {
                                        deer[i].moveLeft = deer[i].move;
                                }
                        }
                        if (deer[i].dist > curMax) {
                                curMax = deer[i].dist;
                                leadDeer = 1 << i;
                        } else if (deer[i].dist == curMax) {
                                leadDeer |= 1 << i;
                        }
                }
                for (int i = 0; i < numDeer; i++) {
                        if ((leadDeer & (1 << i)) != 0) {
                                points[i]++;
                        }
                }
        }

        int maxPoints = 0;
        for (int i = 0; i < numDeer; i++) {
                if (points[i] > maxPoints) {
                        maxPoints = points[i];
                }
        }

        printf("Part 2: Winning Points = %d\n", maxPoints);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numDeer = ll->length;
        input.deer = malloc(input.numDeer * sizeof(struct reindeer));

        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                struct reindeer deer = {0};

                strtok(str, " ");
                for (int i = 0; i < 2; i++) { strtok(NULL, " "); }
                deer.speed = strtol(strtok(NULL, " "), NULL, 10);

                for (int i = 0; i < 2; i++) { strtok(NULL, " "); }
                deer.move = strtol(strtok(NULL, " "), NULL, 10);

                for (int i = 0; i < 6; i++) { strtok(NULL, " "); }
                deer.rest = strtol(strtok(NULL, " "), NULL, 10);

                input.deer[i++] = deer;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day14.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day14.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day14.txt";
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


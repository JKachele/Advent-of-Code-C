/*************************************************
 *File----------src/2015/Day18.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 02, 2026 13:05:00 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

struct grid {
        int size;
        bool **state;
        int **adjacent;
};

struct input {
        struct grid grid;
};

void printGrid(struct grid grid, bool printState) {
        bool (*state)[grid.size] = (bool(*)[grid.size])grid.state;
        int (*adj)[grid.size] = (int(*)[grid.size])grid.adjacent;
        for (int y = 0; y < grid.size; y++) {
                for (int x = 0; x < grid.size; x++) {
                        if (printState) {
                                printf("%c", state[y][x] ? '#' : '.');
                        } else {
                                printf("%d", adj[y][x]);
                        }
                }
                printf("\n");
        }
        printf("\n");
}

struct grid copyGrid(struct grid grid) {
        struct grid copy;
        copy.size = grid.size;
        copy.state = malloc(grid.size * grid.size * sizeof(bool));
        copy.adjacent = malloc(grid.size * grid.size * sizeof(int));
        memcpy(copy.state, grid.state, grid.size * grid.size * sizeof(bool));
        memcpy(copy.adjacent, grid.adjacent, grid.size * grid.size * sizeof(int));
        return copy;
}

void setAdjacent(int size, int adj[][size], int x, int y, bool add) {
        for (int yOff = y - 1; yOff <= y+1; yOff++) {
                if (yOff < 0 || yOff >= size) { continue; }
                for (int xOff = x - 1; xOff <= x+1; xOff++) {
                        if (yOff == y && xOff == x) { continue; }
                        if (xOff < 0 || xOff >= size) { continue; }
                        if (add) {
                                adj[yOff][xOff]++;
                        } else {
                                adj[yOff][xOff]--;
                        }
                }
        }
}

void stepGrid(struct grid grid) {
        bool (*state)[grid.size] = (bool(*)[grid.size])grid.state;
        int (*adj)[grid.size] = (int(*)[grid.size])grid.adjacent;

        // Make copy of adjacent values
        int (*nextAdj)[grid.size] = malloc(grid.size*grid.size*sizeof(int));
        memcpy(nextAdj, adj, grid.size*grid.size*sizeof(int));

        // Update cells and adjacent copy
        for (int y = 0; y < grid.size; y++) {
                for (int x = 0; x < grid.size; x++) {
                        if (state[y][x]) {
                                if (adj[y][x] != 2 && adj[y][x] != 3) {
                                        state[y][x] = false;
                                        setAdjacent(grid.size, nextAdj, x, y, false);
                                }
                        } else if (adj[y][x] == 3) {
                                state[y][x] = true;
                                setAdjacent(grid.size, nextAdj, x, y, true);
                        }
                }
        }

        // Copy new adjacent values to grid
        for (int y = 0; y < grid.size; y++) {
                for (int x = 0; x < grid.size; x++) {
                        adj[y][x] = nextAdj[y][x];
                }
        }
        free(nextAdj);
}

void stepGridCorners(struct grid grid) {
        bool (*state)[grid.size] = (bool(*)[grid.size])grid.state;
        int (*adj)[grid.size] = (int(*)[grid.size])grid.adjacent;

        // Make copy of adjacent values
        int (*nextAdj)[grid.size] = malloc(grid.size*grid.size*sizeof(int));
        memcpy(nextAdj, adj, grid.size*grid.size*sizeof(int));

        // Update cells and adjacent copy
        for (int y = 0; y < grid.size; y++) {
                for (int x = 0; x < grid.size; x++) {
                        // Don't update corners
                        if ((y == 0 || y == grid.size-1) && (x == 0 || x == grid.size-1)) {
                                continue;
                        }
                        if (state[y][x]) {
                                if (adj[y][x] != 2 && adj[y][x] != 3) {
                                        state[y][x] = false;
                                        setAdjacent(grid.size, nextAdj, x, y, false);
                                }
                        } else if (adj[y][x] == 3) {
                                state[y][x] = true;
                                setAdjacent(grid.size, nextAdj, x, y, true);
                        }
                }
        }

        // Copy new adjacent values to grid
        for (int y = 0; y < grid.size; y++) {
                for (int x = 0; x < grid.size; x++) {
                        adj[y][x] = nextAdj[y][x];
                }
        }
        free(nextAdj);
}

void part1(struct input *input) {
        struct grid grid = copyGrid(input->grid);
        // printGrid(grid, true);

        for (int i = 0; i < 100; i++) {
                stepGrid(grid);
        }
        // printGrid(grid, true);

        int numOn = 0;
        bool (*state)[grid.size] = (bool(*)[grid.size])grid.state;
        for (int y = 0; y < grid.size; y++) {
                for (int x = 0; x < grid.size; x++) {
                        if (state[y][x]) {
                                numOn++;
                        }
                }
        }

        printf("Part 1: Lights on = %d\n\n", numOn);
}

void part2(struct input *input) {
        struct grid grid = copyGrid(input->grid);
        bool (*state)[grid.size] = (bool(*)[grid.size])grid.state;
        int (*adj)[grid.size] = (int(*)[grid.size])grid.adjacent;
        // printGrid(grid, true);

        // Turn on 4 corners if not on already
        if (!state[0][0]) {
                state[0][0] = true;
                setAdjacent(grid.size, adj, 0, 0, true);
        }
        if (!state[0][grid.size-1]) {
                state[0][grid.size-1] = true;
                setAdjacent(grid.size, adj, 0, grid.size-1, true);
        }
        if (!state[grid.size-1][0]) {
                state[grid.size-1][0] = true;
                setAdjacent(grid.size, adj, grid.size-1, 0, true);
        }
        if (!state[grid.size-1][grid.size-1]) {
                state[grid.size-1][grid.size-1] = true;
                setAdjacent(grid.size, adj, grid.size-1, grid.size-1, true);
        }

        for (int i = 0; i < 100; i++) {
                stepGridCorners(grid);
        }
        // printGrid(grid, true);

        int numOn = 0;
        for (int y = 0; y < grid.size; y++) {
                for (int x = 0; x < grid.size; x++) {
                        if (state[y][x]) {
                                numOn++;
                        }
                }
        }

        printf("Part 2: Lights on = %d\n", numOn);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        struct grid grid = {0};
        grid.size = ll->length;
        grid.state = calloc(grid.size * grid.size, sizeof(bool));
        grid.adjacent = calloc(grid.size * grid.size, sizeof(int));
        bool (*state)[grid.size] = (bool(*)[grid.size])grid.state;
        int (*adj)[grid.size] = (int(*)[grid.size])grid.adjacent;

        int y = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                for (int x = 0; x < grid.size; x++) {
                        if (str[x] == '#') {
                                state[y][x] = true;
                                setAdjacent(grid.size, adj, x, y, true);
                        }
                }
                y++;
        }

        input.grid = grid;
        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day18.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day18.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day18.txt";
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


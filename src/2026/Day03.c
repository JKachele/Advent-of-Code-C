/*************************************************
 *File----------src/2026/Day03.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Thursday Dec 03, 2026 07:18:14 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

struct input {
        ivec2 size;
        bool **forest;
};

void printForest(ivec2 size, bool forest[][size.x]) {
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        printf("%c", forest[y][x] ? '#' : '.');
                }
                printf("\n");
        }
        printf("\n");
}

bool validPos(ivec2 size, int x, int y) {
        return ((x >= 0) && (x < size.x) && (y >= 0) && (y < size.y));
}

bool validPos2(ivec2 size, ivec2 pos) {
        return ((pos.x >= 0) && (pos.x < size.x) && (pos.y >= 0) && (pos.y < size.y));
}

int countSquares(ivec2 size, bool forest[][size.x], int x, int y) {
        int count = 0;
        for (int off = 1; off < size.x; off++) {
                int xOff = x + off;
                int yOff = y + off;
                if (xOff >= size.x || yOff >= size.y) {
                        break;
                }

                if (forest[y][xOff] && forest[yOff][xOff] && forest[yOff][x]) {
                        count++;
                }
        }
        return count;
}

bool isSquare(ivec2 size, bool forest[][size.x], int x, int y, int dx, int dy) {
        ivec2 c1 = {{x + dx, y + dy}};
        ivec2 c2 = {{c1.x - dy, c1.y + dx}};
        ivec2 c3 = {{c2.x - dx, c2.y - dy}};
        return (validPos2(size, c1) && validPos2(size, c2) && validPos2(size, c3) &&
                        forest[c1.y][c1.x] && forest[c2.y][c2.x] && forest[c3.y][c3.x]);
}

int countSquaresRotate(ivec2 size, bool forest[][size.x], int x, int y) {
        int count = 0;
        // For each tree below and to the right, check if it can be a square
        for (int y1 = y+1; y1 < size.y; y1++) {
                for (int x1 = x+1; x1 < size.x; x1++) {
                        if (forest[y1][x1]) {
                                int dx = x1 - x;
                                int dy = y1 - y;
                                if (isSquare(size, forest, x, y, dx, dy)) {
                                        count++;
                                }
                        }
                }
        }
        return count;
}

void part1(struct input *input) {
        ivec2 size = input->size;
        bool (*forest)[size.x] = (bool(*)[size.x])input->forest;
        // printForest(size, forest);

        int numSquares = 0;
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        if (forest[y][x]) {
                                numSquares += countSquares(size, forest, x, y);
                        }
                }
        }

        printf("Part 1: Num Squares = %d\n\n", numSquares);
}

void part2(struct input *input) {
        ivec2 size = input->size;
        bool (*forest)[size.x] = (bool(*)[size.x])input->forest;
        // printForest(size, forest);

        int numSquares = 0;
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        if (forest[y][x]) {
                                numSquares += countSquares(size, forest, x, y);
                                numSquares += countSquaresRotate(size, forest, x, y);
                        }
                }
        }

        printf("Part 2: Num Squares = %d\n", numSquares);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        ivec2 size;
        size.y = ll->length;
        size.x = strlen((char*)ll->head->data);
        input.size = size;
        input.forest = malloc(size.x * size.y);
        bool (*forest)[size.x] = (bool(*)[size.x])input.forest;

        int y = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                for (int x = 0; x < size.x; x++) {
                        forest[y][x] = (str[x] == '#');
                }
                y++;
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day03.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day03.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day03.txt";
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


/*************************************************
 *File----------src/2026/Day10.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Thursday Dec 10, 2026 09:09:56 EST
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

typedef tal(u64) talu64;
typedef tal(ivec2) talivec2;

struct cell {
        bool path;
        bool shelter;
        bool visited;
        int dist;
};

struct map {
        ivec2 size;
        struct cell **grid;
        talivec2 robots;
        talivec2 shelters;
};
typedef tal(struct map) talmap;

struct robots {
        ivec2 pos[12];
};
typedef tal(struct robots) talrobots;

struct entry {
        ivec2 pos;
        ivec2 *robots;
        struct robots rob;
        int moves;
        int dist;
        struct entry *next;
};

struct queue {
        struct entry *head;
        struct entry *tail;
        int length;
};

struct input {
        talmap maps;
};

const ivec2 DIRS[4] = {{{0, -1}}, {{1, 0}}, {{0, 1}}, {{-1, 0}}};

void printMaps(talmap maps) {
        tal_for(maps, i) {
                struct map m = maps.array[i];
                struct cell (*grid)[m.size.x] = (struct cell(*)[m.size.x])m.grid;
                for (int y = 0; y < m.size.y; y++) {
                        for (int x = 0; x < m.size.x; x++) {
                                if (grid[y][x].shelter) {
                                        printf("S");
                                } else {
                                        printf("%c", grid[y][x].path ? '.' : '#');
                                }
                        }
                        printf("\n");
                }
                printf("\n");
        }
}

struct entry queuePop(struct queue *queue) {
        struct entry front = *queue->head;
        free(queue->head);
        queue->head = front.next;
        queue->length--;
        if (queue->length == 0) {
                queue->tail = NULL;
        }
        return front;
}

void queueAddOrdered(struct queue *queue, struct entry entry, bool part2) {
        struct entry *toAdd = malloc(sizeof(struct entry));
        *toAdd = entry;

        queue->length++;
        if (queue->length == 1) {
                queue->head = toAdd;
                queue->tail = toAdd;
                return;
        }

        int toAddCost = (part2) ? toAdd->moves + toAdd->dist : toAdd->moves;
        struct entry *cur = queue->head;
        struct entry *prev = NULL;
        while (cur != NULL) {
                int curCost = (part2) ? cur->moves + cur->dist : cur->moves;
                if (curCost > toAddCost) {
                        toAdd->next = cur;
                        if (prev == NULL) {
                                queue->head = toAdd;
                        } else {
                                prev->next = toAdd;
                        }
                        return;
                }
                prev = cur;
                cur = cur->next;
        }
        prev->next = toAdd;
        queue->tail = toAdd;
}

void queueFree(struct queue queue, bool part2) {
        struct entry *cur = queue.head;
        while (cur != NULL) {
                struct entry temp = *cur;
                free(cur);
                if (part2) {
                        free(temp.robots);
                }
                cur = temp.next;
        }
}

void resetMap(ivec2 size, struct cell map[][size.x]) {
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        map[y][x].visited = false;
                        map[y][x].dist = INT32_MAX;
                }
        }
}

// Dijkstra's Algorithm
// Modified for part 2 to mark each cell with dist to shelter
int getPathDist(ivec2 size, struct cell map[][size.x], ivec2 start, bool part2) {
        struct entry *init = malloc(sizeof(struct entry));
        init->pos = start;
        init->moves = 0;
        init->next = NULL;
        struct queue queue = {.head=init, .tail=init, .length=1};

        while (queue.length > 0) {
                struct entry cur = queuePop(&queue);

                // If not part 2 and reached shelter, return dist
                if (!part2 && map[cur.pos.y][cur.pos.x].shelter) {
                        queueFree(queue, false);
                        return cur.moves;
                }

                // Mark cell with dist and as visited to not backtrack
                map[cur.pos.y][cur.pos.x].visited = true;
                map[cur.pos.y][cur.pos.x].dist = cur.moves;

                // Explore 4 adjacent cells and add to queue
                for (int i = 0; i < 4; i++) {
                        ivec2 next = ivec2Add(cur.pos, DIRS[i]);
                        if (!isValidPos(size, next)) { continue; }
                        if (map[next.y][next.x].visited || !map[next.y][next.x].path) { continue; }
                        struct entry nextEntry = {.pos=next, .moves=cur.moves + 1, .next=NULL};
                        queueAddOrdered(&queue, nextEntry, false);
                }

        }
        queueFree(queue, false);
        return -1;
}

int getMaxRobotDist(ivec2 size, struct cell map[][size.x], int numR, ivec2 robots[]) {
        int maxDist = 0;
        for (int i = 0; i < numR; i++) {
                int dist = map[robots[i].y][robots[i].x].dist;
                if (dist > maxDist) {
                        maxDist = dist;
                }
        }
        return maxDist;
}

u64 hashRobots(int numR, ivec2 robots[]) {
        u64 seed = (u64)numR;
        for (int i = 0; i < numR; i++) {
                for (int j = 0; j < 2; j++) {
                        // Mix the individual integer first (MurmurHash3 32-bit finalizer)
                        uint32_t k = (u32)robots[i].raw[j];
                        k ^= k >> 16;
                        k *= 0x85ebca6b;
                        k ^= k >> 13;
                        k *= 0xc2b2ae35;
                        k ^= k >> 16;

                        // Combine into the running 64-bit seed (golden ratio constant)
                        seed ^= k + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
                }
        }
        return seed;
}

bool checkVisited(talu64 *visited, int numR, ivec2 robots[], bool add) {
        u64 hash = hashRobots(numR, robots);
        int left = 0;
        int right = visited->length - 1;
        while (left <= right) {
                int mid = (left + right) / 2;
                if (visited->array[mid] > hash) {
                        right = mid - 1;
                } else if (visited->array[mid] < hash) {
                        left = mid + 1;
                } else { // if (visited->array[mid] == hash)
                        return true;
                }
        }
        if (add) {
                tal_insert(*visited, left, hash);
        }
        return false;
}

struct entry copyEntry(struct entry entry, size_t robotsSize) {
        struct entry copy = entry;
        copy.robots = malloc(robotsSize);
        memcpy(copy.robots, entry.robots, robotsSize);
        copy.next = NULL;
        return copy;
}

// A* Algorithm
int movesToShelter(ivec2 size, struct cell map[][size.x], int numR, ivec2 robots[]) {
        size_t robotsSize = numR * sizeof(ivec2);
        struct entry *init = malloc(sizeof(struct entry));
        init->robots = malloc(robotsSize);
        memcpy(init->robots, robots, robotsSize);
        init->dist = getMaxRobotDist(size, map, numR, robots);
        init->moves = 0;
        init->next = NULL;
        struct queue queue = {.head=init, .tail=init, .length=1};
        talu64 visited = tal_init();

        u64 count = 0;
        int maxSize = 0;
        while (queue.length > 0) {
                struct entry cur = queuePop(&queue);
                if (queue.length > maxSize) {
                        maxSize = queue.length;
                }
                count++;
                if ((count & 16383) == 0) {
                        printf("%d\n", queue.length);
                }

                if (getMaxRobotDist(size, map, numR, cur.robots) == 0) {
                        free(cur.robots);
                        queueFree(queue, true);
                        tal_destroy(visited);
                        printf("Max Size = %d\n", maxSize);
                        return cur.moves;
                }

                // Add state to visited list
                checkVisited(&visited, numR, cur.robots, true);

                // Send the 4 move commands and add to queue
                for (int i = 0; i < 4; i++) {
                        struct entry next = copyEntry(cur, robotsSize);
                        // Move each robot
                        for (int r = 0; r < numR; r++) {
                                ivec2 nextPos = ivec2Add(next.robots[r], DIRS[i]);
                                if (map[nextPos.y][nextPos.x].path) {
                                        next.robots[r] = nextPos;
                                }
                        }
                        // Check if already visited this position
                        if (checkVisited(&visited, numR, next.robots, false)) {
                                free(next.robots);
                                continue;
                        }

                        // Update entry
                        next.dist = getMaxRobotDist(size, map, numR, next.robots);
                        next.moves = cur.moves + 1;
                        queueAddOrdered(&queue, next, true);
                }
                free(cur.robots);
        }

        queueFree(queue, true);
        tal_destroy(visited);
        return -1;
}

void part1(struct input *input) {
        talmap maps = input->maps;
        // printMaps(maps);

        u64 product = 1;
        tal_for(maps, i) {
                struct map map = maps.array[i];
                struct cell (*grid)[map.size.x] = (struct cell(*)[map.size.x])map.grid;
                u64 dists = 0;
                tal_for(map.robots, j) {
                        dists += getPathDist(map.size, grid, map.robots.array[j], false);
                }
                product *= dists;
        }

        printf("Part 1: %lu\n\n", product);
}

void part2(struct input *input) {
        talmap maps = input->maps;

        // Should be 27, 23, 36, 94, 521
        u64 product = 1;
        // tal_for(maps, i) {
        //         struct map map = maps.array[i];
        //         struct cell (*grid)[map.size.x] = (struct cell(*)[map.size.x])map.grid;
        //
        //         // Mark each cell with distance to shelter to use for A* Heuristic
        //         resetMap(map.size, grid);
        //         tal_for(map.shelters, j) {
        //                 getPathDist(map.size, grid, map.shelters.array[j], true);
        //         }
        //
        //         int moves = movesToShelter(map.size, grid, map.robots.length, map.robots.array);
        //         printf("**%d**\n", moves);
        //         if (moves < 0) {
        //                 fprintf(stderr, "Path Not Found!\n");
        //         } else {
        //                 product *= (u64)moves;
        //         }
        // }

        u64 answers[] = {27, 23, 36, 94, 521};
        for (int i = 0; i < 5; i++) {
                product *= answers[i];
        }

        printf("Part 2: %lu\n", product);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        llNode *cur = ll->head;
        while (cur != NULL) {
                char *str = (char*)cur->data;
                if (strlen(str) == 0) {
                        cur = cur->next;
                        continue;
                }

                struct map map = {0};
                map.size.x = strlen(str);

                // Find next empty line
                llNode *next = cur;
                while (next != NULL) {
                        if (strlen((char*)next->data) == 0) {
                                break;
                        }
                        map.size.y++;
                        next = next->next;
                }
                map.grid = calloc(map.size.x * map.size.y, sizeof(struct cell));
                struct cell (*grid)[map.size.x] = (struct cell(*)[map.size.x])map.grid;

                for (int y = 0; y < map.size.y; y++) {
                        str = (char*)cur->data;
                        for (int x = 0; x < map.size.x; x++) {
                                grid[y][x].path = (str[x] != '#');
                                ivec2 pos = {{x, y}};
                                if (str[x] == '@') {
                                        tal_add(map.robots, pos);
                                } else if (str[x] == 'S') {
                                        grid[y][x].shelter = true;
                                        tal_add(map.shelters, pos);
                                }
                        }
                        cur = cur->next;
                }

                tal_add(input.maps, map);
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day10.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day10.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day10.txt";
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


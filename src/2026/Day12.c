/*************************************************
 *File----------src/2026/Day12.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 16, 2026 17:09:37 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"
#include "../lib/tllist.h"

#define INPUT_BUFFER_SIZE 1024
#define NUM_EXPANSIONS 8

typedef tal(ivec3) talivec3;

enum direction {
        UP,
        RIGHT,
        DOWN,
        LEFT
};

struct entry {
        ivec2 pos;
        int dir;
        int64 dist;
};
typedef tal(struct entry) talqueue;

struct room {
        char id;
        u8 **recursive;
        bool **mundane;
        int64 dists[NUM_EXPANSIONS+1][4][4];
};
typedef tal(struct room) talroom;

struct input {
        int size;
        talroom rooms;
};

static const ivec2 DIRS[4] = {{{0, -1}}, {{1, 0}}, {{0, 1}}, {{-1, 0}}};
static const ivec3 DIRS3[4] = {{{0, -1, 1}}, {{1, 0, 1}}, {{0, 1, 1}}, {{-1, 0, 1}}};

void printRoom(int size, struct room r, int index) {
        u8 (*recursive)[size] = (u8(*)[size])r.recursive;
        bool (*mundane)[size] = (bool(*)[size])r.mundane;
        printf("Room %c(%d):\n", r.id, index);
        for (int y = 0; y < size; y++) {
                for (int x = 0; x < size; x++) {
                        printf("%2d ", recursive[y][x]);
                }
                printf("\n");
        }
        printf("\n");
        for (int y = 0; y < size; y++) {
                for (int x = 0; x < size; x++) {
                        printf("%c", mundane[y][x] ? '.' : '#');
                }
                printf("\n");
        }
        printf("\n");
        printf("Dists:\n");
        for (int d = 0; d <= NUM_EXPANSIONS; d++) {
                printf("%d: ", d);
                for (int i = 0; i < 4; i++) {
                        printf("{%d: ", i);
                        for (int j = 0; j < 4; j++) {
                                printf("%ld ", r.dists[d][i][j]);
                        }
                        printf("} ");
                }
                printf("\n");
        }
        printf("\n");
}

void printRooms(int size, talroom rooms) {
        tal_for(rooms, i) {
                printRoom(size, rooms.array[i], i);
        }
}

void bfs(int size, bool room[][size], int64 dists[][size], ivec2 start) {
        for (int y = 0; y < size; y++) {
                for (int x = 0; x < size; x++) {
                        dists[y][x] = -1;
                }
        }

        bool visited[size][size];
        memset(visited, 0, size * size);

        talivec3 queue = tal_init();
        ivec3 init = {{start.x, start.y, 0}};
        tal_add(queue, init);

        ivec2 size2 = {{size, size}};
        while (queue.length > 0) {
                ivec3 cur = tal_pop_front(queue);

                if (visited[cur.y][cur.x]) {
                        continue;
                }
                visited[cur.y][cur.x] = true;

                dists[cur.y][cur.x] = cur.z;
                for (int i = 0; i < 4; i++) {
                        ivec3 next = ivec3Add(cur, DIRS3[i]);
                        if (!isValidPos(size2, (ivec2){{next.x, next.y}})) { continue; }
                        if (visited[next.y][next.x]) { continue; }
                        if (!room[next.y][next.x]) { continue; }
                        tal_add(queue, next);
                }
        }
}

void getDists(int size, struct room *room) {
        bool (*mundane)[size] = (bool(*)[size])room->mundane;
        int mid = size / 2;
        //                      Top           Right          Bottom          Left
        ivec2 entries[4] = {{{mid, 0}}, {{size-1, mid}}, {{mid, size-1}}, {{0, mid}}};

        for (int i = 0; i < 4; i++) {
                int64 dists[size][size];
                bfs(size, mundane, dists, entries[i]);
                for (int j = 0; j < 4; j++) {
                        room->dists[0][i][j] = dists[entries[j].y][entries[j].x];
                }
        }
}

void queueAdd(talqueue *queue, struct entry entry) {
        int left = 0;
        int right = queue->length - 1;
        while (left <= right) {
                int mid = (left + right) / 2;
                struct entry cur = queue->array[mid];
                if (cur.dist == entry.dist) {
                        tal_insert(*queue, mid, entry);
                        return;
                } else if (cur.dist < entry.dist) {
                        left = mid + 1;
                } else { // if (cur.dist > entry.dist)
                        right = mid - 1;
                }
        }
        tal_insert(*queue, left, entry);
}

void recursiveBFS(int size, talroom rooms, int index, int depth, int64 dists[][size][4],
                ivec2 start, int startDir) {
        for (int y = 0; y < size; y++) {
                for (int x = 0; x < size; x++) {
                        for (int d = 0; d < 4; d++) {
                                dists[y][x][d] = -1;
                        }
                }
        }

        bool visited[size][size][4];
        memset(visited, 0, size * size * 4);

        talqueue queue = tal_init();
        struct entry init = {start, startDir, 0};
        tal_add(queue, init);

        u8 (*room)[size] = (u8(*)[size])rooms.array[index].recursive;

        while (queue.length != 0) {
                struct entry cur = tal_pop_front(queue);
                struct room curRoom = rooms.array[room[cur.pos.y][cur.pos.x]];

                if (visited[cur.pos.y][cur.pos.x][cur.dir]) {
                        continue;
                }
                visited[cur.pos.y][cur.pos.x][cur.dir] = true;

                dists[cur.pos.y][cur.pos.x][cur.dir] = cur.dist;
                for (int d = 0; d < 4; d++) {
                        // Move to the 3 other sides of the room and the adjacent room
                        if (d == cur.dir) {
                                // Move to adjacent room
                                ivec2 nextPos = ivec2Add(cur.pos, DIRS[d]);
                                if (!isValidPos((ivec2){{size, size}}, nextPos)) { continue; }

                                // Top goes to bottom, left to right, etc.
                                int nextSide = (d + 2) % 4;
                                if (visited[nextPos.y][nextPos.x][nextSide]) { continue; }

                                struct entry next = {nextPos, nextSide, cur.dist + 1};
                                queueAdd(&queue, next);
                                continue;
                        }

                        // Move to 3 oher sides
                        if (visited[cur.pos.y][cur.pos.x][d]) { continue; }
                        int64 distAdd = curRoom.dists[depth-1][cur.dir][d];
                        if (distAdd < 0) { continue; }
                        struct entry next = {cur.pos, d, cur.dist + distAdd};
                        queueAdd(&queue, next);
                }
        }
}

void getRecursiveDists(int size, talroom rooms, int index, int depth) {
        struct room *room = &rooms.array[index];
        u8 (*recursive)[size] = (u8(*)[size])room->recursive;
        int mid = size / 2;
        //                      Top           Right          Bottom          Left
        ivec2 entries[4] = {{{mid, 0}}, {{size-1, mid}}, {{mid, size-1}}, {{0, mid}}};

        for (int i = 0; i < 4; i++) {
                int64 dists[size][size][4];
                recursiveBFS(size, rooms, index, depth, dists, entries[i], i);
                for (int j = 0; j < 4; j++) {
                        room->dists[depth][i][j] = dists[entries[j].y][entries[j].x][j];
                }
        }
}

int64 findShortestPath(int size, talroom rooms, int index) {
        struct room *room = &rooms.array[index];
        u8 (*recursive)[size] = (u8(*)[size])room->recursive;

        // Test every room on left side
        int64 minDist = INT64_MAX;
        for (int i = 0; i < size; i++) {
                int64 dists[size][size][4];
                ivec2 start = {{0, i}};
                recursiveBFS(size, rooms, index, NUM_EXPANSIONS+1, dists, start, LEFT);
                // Search rooms on right side for min dist
                for (int j = 0; j < size; j++) {
                        int64 dist = dists[j][size-1][RIGHT];
                        if (dist >= 0 && dist < minDist) {
                                minDist = dist;
                        }
                }
        }
        return minDist;
}

void part1(struct input *input) {
        int size = input->size;
        talroom rooms = input->rooms;
        // printRooms(size, rooms);

        // Change recursive map of tooms from chars to indexes of rooms
        int charIndex[128];
        tal_for(rooms, i) {
                charIndex[(u8)rooms.array[i].id] = i;
        }
        tal_for(rooms, i) {
                struct room r = rooms.array[i];
                u8 (*recursive)[size] = (u8(*)[size])r.recursive;
                for (int y = 0; y < size; y++) {
                        for (int x = 0; x < size; x++) {
                                recursive[y][x] = charIndex[recursive[y][x]];
                        }
                }
        }

        // Get the dists for the mundane maps
        tal_for(rooms, i) {
                getDists(size, &rooms.array[i]);
        }

        // Get the dists for the recursive maps
        for (int i = 1; i <= NUM_EXPANSIONS; i++) {
                tal_for(rooms, j) {
                        getRecursiveDists(size, rooms, j, i);
                }
        }
        // printRooms(size, rooms);

        // Find shortest path from left to right side of T
        int indexT = charIndex['T'];
        int64 minPath = findShortestPath(size, rooms, indexT);

        printf("Part 1: %ld\n\n", minPath);
}

void part2(struct input *input) {
        printf("Part 2: \n");
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        int size = strlen((char*)ll->head->next->next->data);
        input.size = size;

        bool new = true;
        bool recursive = true;
        int y = 0;
        struct room curRoom = {0};
        llNode *cur = ll->head;
        for (int i = 0; cur != NULL; i++) {
                char *str = (char*)cur->data;
                if (new) {
                        curRoom.id = str[6];
                        curRoom.recursive = malloc(size * size);
                        curRoom.mundane = malloc(size * size);
                        new = false;
                        cur = cur->next->next;
                        continue;
                }

                if (strlen(str) == 0) {
                        y = 0;
                        if (recursive) {
                                recursive = false;
                        } else {
                                recursive = true;
                                new = true;
                                tal_add(input.rooms, curRoom);
                                cur = cur->next;
                        }
                        cur = cur->next;
                        continue;
                }

                for (int x = 0; x < size; x++) {
                        char (*recur)[size] = (char(*)[size])curRoom.recursive;
                        bool (*mundane)[size] = (bool(*)[size])curRoom.mundane;
                        if (recursive) {
                                recur[y][x] = str[x];
                        } else {
                                mundane[y][x] = (str[x] == '.');
                        }
                }
                y++;

                cur = cur->next;
        }
        tal_add(input.rooms, curRoom);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day12.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day12.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day12.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        }
        // llist_print(ll, printInput);

        struct input input = parseInput(ll);
        llist_free(ll);
        clock_t parse = clock();
        part1(&input);
        clock_t pt1 = clock();
        clock_t end = clock();

        double parseTime = ((double)(parse - begin) / CLOCKS_PER_SEC) * 1000;
        double pt1Time = ((double)(pt1 - parse) / CLOCKS_PER_SEC) * 1000;
        double totalTime = ((double)(end - begin) / CLOCKS_PER_SEC) * 1000;
        printf("Execution Time (ms) - Input Parse: %f, Part1: %f, Total: %f\n", 
                        parseTime, pt1Time, totalTime);

        return 0;
}


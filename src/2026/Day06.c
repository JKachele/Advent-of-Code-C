/*************************************************
 *File----------src/2026/Day06.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Monday Dec 07, 2026 09:09:08 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

typedef tal(int) talint;

typedef union mat3 {
        int raw[3][3];
        struct {
                int m00, m01, m02;
                int m10, m11, m12;
                int m20, m21, m22;
        };
} mat3;

struct connection {
        int from;
        talint to;
};

struct input {
        int numCons;
        struct connection *cons;
        int numLights;
};

static ivec2 LIGHT_POS[4] = {
        {{-1, -1}},     // Light 0 doesnt Exist
        {{47, 30}},
        {{29, 59}},
        {{56, 35}}
};
static int TARGET = 2026;

void printGrid(ivec2 size, int grid[][size.x]) {
        for (int y = 0; y < size.y; y++) {
                for (int x = 0; x < size.x; x++) {
                        printf("%d ", grid[y][x]);
                }
                printf("\n");
        }
        printf("\n");
}

void printMat3(mat3 m) {
        for (int y = 0; y < 3; y++) {
                for (int x = 0; x < 3; x++) {
                        printf("%d ", m.raw[y][x]);
                }
                printf("\n");
        }
        printf("\n");
}

void createLightArray(int numCons, struct connection cons[], talint lights[]) {
        for (int i = 0; i < numCons; i++) {
                struct connection con = cons[i];
                tal_for(con.to, j) {
                        int to = con.to.array[j];
                        tal_add(lights[con.from], to);
                        tal_add(lights[to], con.from);
                }
        }
}

int findCenter(int numLights, talint lights[]) {
        bool removed[numLights];
        memset(removed, 0, numLights);

        int numRemoved = 0;
        while (numRemoved < (numLights - 1)) {
                // Find all lights with less than 4 connections and remove them
                talint toRemove = tal_init();
                for (int i = 0; i < numLights; i++) {
                        if (removed[i] || lights[i].length == 4) { continue; }
                        removed[i] = true;
                        numRemoved++;
                        tal_add(toRemove, i);
                }

                tal_for(toRemove, i) {
                        int id = toRemove.array[i];
                        tal_for(lights[id], j) {
                                int id2 = lights[id].array[j];
                                if (removed[id2]) { continue; }
                                tal_for(lights[id2], k) {
                                        if (lights[id2].array[k] == id) {
                                                tal_remove(lights[id2], k);
                                                break;
                                        }
                                }
                        }
                }
                tal_destroy(toRemove);
        }

        // Find last light
        for (int i = 0; i < numLights; i++) {
                if (!removed[i]) {
                        return i;
                }
        }

        return 0;
}

int findCorner(int numLights, talint lights[]) {
        // Corners only have 2 connections
        for (int i = 0; i < numLights; i++) {
                if (lights[i].length == 2) {
                        return i;
                }
        }
        return -1;
}

ivec2 getDimensions(talint lights[], int corner) {
        ivec2 size = {{2, 2}};

        for (int i = 0; i < 2; i++) {
                int curId = lights[corner].array[i];
                int prevId = corner;
                talint cur = lights[curId];
                while (cur.length > 2) {
                        size.raw[i]++;
                        tal_for(cur, j) {
                                int nextId = cur.array[j];
                                if (nextId == prevId) { continue; }
                                if (lights[nextId].length < 4) {
                                        prevId = curId;
                                        curId = nextId;
                                        cur = lights[curId];
                                        break;
                                }
                        }
                }
        }

        return size;
}

int findLight(ivec2 size, int grid[][size.x], talint lights[], int x, int y) {
        if (y == 0) {
                int left = grid[0][x-1];
                int left2 = grid[0][x-2];
                // Find light that is an edge or corner that connects to left but isnt left2
                tal_for(lights[left], i) {
                        int id = lights[left].array[i];
                        if (id == left2) { continue; }
                        if (lights[id].length < 4) {
                                return id;
                        }
                }
        } else if (x == 0) {
                int top = grid[y-1][0];
                int top2 = grid[y-2][0];
                // Find light that is an edge or corner that connects to top but isnt top2
                tal_for(lights[top], i) {
                        int id = lights[top].array[i];
                        if (id == top2) { continue; }
                        if (lights[id].length < 4) {
                                return id;
                        }
                }
        } else {
                // Has a light above and to the left of it
                int top = grid[y-1][x];
                int left = grid[y][x-1];
                int diag = grid[y-1][x-1];
                // Find light both top and left are connected to that isnt the diagonal light
                tal_for(lights[top], i) {
                        if (lights[top].array[i] == diag) { continue; }
                        tal_for(lights[left], j) {
                                if (lights[top].array[i] == lights[left].array[j]) {
                                        return lights[top].array[i];
                                }
                        }
                }
        }

        return 0;
}

void fillGrid(ivec2 size, int grid[][size.x], ivec2 lightPos[], talint lights[], int corner) {
        // Starting from corner, fill grid with lights so each light is connected to adjacent
        grid[0][0] = corner;
        grid[1][0] = lights[corner].array[0];
        grid[0][1] = lights[corner].array[1];
        lightPos[corner] = (ivec2){{0, 0}};
        lightPos[grid[1][0]] = (ivec2){{1, 0}};
        lightPos[grid[0][1]] = (ivec2){{0, 1}};
        for (int i = 2; i <= size.x+size.y; i++) {
                for (int y = 0; y <=i; y++) {
                        int x = i - y;
                        if (x >= size.x || y >= size.y) { continue; }
                        grid[y][x] = findLight(size, grid, lights, x, y);
                        lightPos[grid[y][x]] = (ivec2){{x, y}};
                }
        }
}

mat3 rotateAroundPoint(ivec2 p) {
        mat3 rotate = {{{0, -1, p.x + p.y},
                        {1,  0, p.y - p.x},
                        {0,  0, 1        }}};
        return rotate;
}

mat3 reflectAcrossPoint(ivec2 p) {
        mat3 reflect = {{{-1, 0, 2*p.x},
                         { 0, 1, 0    },
                         { 0, 0, 1    }}};
        return reflect;
}

mat3 addTransform(mat3 t1, mat3 t2) {
        mat3 result;
        result.m00 = (t2.m00 * t1.m00) + (t2.m01 * t1.m10) + (t2.m02 * t1.m20);
        result.m10 = (t2.m10 * t1.m00) + (t2.m11 * t1.m10) + (t2.m12 * t1.m20);
        result.m20 = (t2.m20 * t1.m00) + (t2.m21 * t1.m10) + (t2.m22 * t1.m20);
        result.m01 = (t2.m00 * t1.m01) + (t2.m01 * t1.m11) + (t2.m02 * t1.m21);
        result.m11 = (t2.m10 * t1.m01) + (t2.m11 * t1.m11) + (t2.m12 * t1.m21);
        result.m21 = (t2.m20 * t1.m01) + (t2.m21 * t1.m11) + (t2.m22 * t1.m21);
        result.m02 = (t2.m00 * t1.m02) + (t2.m01 * t1.m12) + (t2.m02 * t1.m22);
        result.m12 = (t2.m10 * t1.m02) + (t2.m11 * t1.m12) + (t2.m12 * t1.m22);
        result.m22 = (t2.m20 * t1.m02) + (t2.m21 * t1.m12) + (t2.m22 * t1.m22);
        return result;
}

ivec2 applyTransform(ivec2 light, mat3 transform) {
        ivec2 product;
        product.x = (transform.m00 * light.x) + (transform.m01 * light.y) + transform.m02;
        product.y = (transform.m10 * light.x) + (transform.m11 * light.y) + transform.m12;
        return product;
}

void part1(struct input *input) {
        int numCons = input->numCons;
        struct connection *cons = input->cons;
        int numLights = input->numLights;

        // Create array of lights and what they are connected to
        talint lights[numLights];
        memset(lights, 0, numLights * sizeof(talint));
        createLightArray(numCons, cons, lights);

        int center = findCenter(numLights, lights);

        printf("Part 1: Center = %d\n\n", center);
}

void part2(struct input *input) {
        int numCons = input->numCons;
        struct connection *cons = input->cons;
        int numLights = input->numLights;

        // Create array of lights and what they are connected to
        talint lights[numLights];
        memset(lights, 0, numLights * sizeof(talint));
        createLightArray(numCons, cons, lights);

        int corner = findCorner(numLights, lights);
        ivec2 size = getDimensions(lights, corner);

        int grid[size.y][size.x];
        ivec2 lightPos[numLights];
        memset(grid, 0, size.x * size.y * sizeof(int));
        fillGrid(size, grid, lightPos, lights, corner);
        // printGrid(size, grid);

        mat3 transform = {{{1, 0, 0},
                           {0, 1, 0},
                           {0, 0, 1}}};

        // Get translation to put light 1 at target
        transform.m02 = LIGHT_POS[1].x - lightPos[1].x;
        transform.m12 = LIGHT_POS[1].y - lightPos[1].y;

        // Move light 2 with translation and find rotation / reflection to put at target
        ivec2 light2 = applyTransform(lightPos[2], transform);
        mat3 rotate = rotateAroundPoint(LIGHT_POS[1]);
        bool found = false;
        for (int i = 0; i < 4; i++) {
                if (ivec2Eq(light2, LIGHT_POS[2])) {
                        found = true;
                        break;
                }
                light2 = applyTransform(light2, rotate);
                transform = addTransform(transform, rotate);
        }

        if (!found) {
                mat3 reflect = reflectAcrossPoint(LIGHT_POS[1]);
                light2 = applyTransform(light2, reflect);
                transform = addTransform(transform, reflect);
                for (int i = 0; i < 4; i++) {
                        if (ivec2Eq(light2, LIGHT_POS[2])) {
                                found = true;
                                break;
                        }
                        light2 = applyTransform(light2, rotate);
                        transform = addTransform(transform, rotate);
                }
        }
        // printMat3(transform);

        // Chech transform with light 3
        ivec2 light3 = applyTransform(lightPos[3], transform);
        if (!ivec2Eq(light3, LIGHT_POS[3])) {
                fprintf(stderr, "Transform did not work!\n");
                return;
        }

        ivec2 targetLight = applyTransform(lightPos[TARGET], transform);

        printf("Part 2: Target -> %d,%d\n", targetLight.x, targetLight.y);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numCons = ll->length;
        input.cons = malloc(input.numCons * sizeof(struct connection));

        llNode *cur = ll->head;
        int maxLight = 0;
        for (int i = 0; i < ll->length; i++) {
                char *str = (char*)cur->data;

                struct connection con = {0};
                con.from = strtol(strtok(str, "-"), NULL, 10);
                if (con.from > maxLight) {
                        maxLight = con.from;
                }

                char *tok = strtok(NULL, ",");
                while (tok != NULL) {
                        int to = strtol(tok, NULL, 10);
                        tal_add(con.to, to);
                        if (to > maxLight) {
                                maxLight = to;
                        }

                        tok = strtok(NULL, ",");
                }

                input.cons[i] = con;
                cur = cur->next;
        }
        input.numLights = maxLight + 1;

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day06.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day06.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
                LIGHT_POS[1] = (ivec2){{11, 20}};
                LIGHT_POS[2] = (ivec2){{10, 22}};
                LIGHT_POS[3] = (ivec2){{12, 20}};
                TARGET = 7;
        } else {
                char *file = "assets/inputs/2026/Day06.txt";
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


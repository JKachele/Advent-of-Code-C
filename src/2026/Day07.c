/*************************************************
 *File----------src/2026/Day07.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Monday Dec 07, 2026 12:17:30 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <math.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024

typedef struct {
        double r;
        double i;
} complex;

enum type {
        IMMEDIATE,
        OFFSET,
        BETWEEN
};

struct instruction {
        bool valid;
        int point;
        enum type type;
        union {
                struct {
                        ivec2 pos;
                };
                struct {
                        int offsetPoint;
                        ivec2 offset;
                };
                struct {
                        int point1;
                        int point2;
                };
        };
};
typedef tal(struct instruction) talinstr;

struct point {
        bool found;
        bool working;
        ivec2 pos;
        struct instruction instr;
        talinstr instrs;
        talinstr related;
};

struct input {
        int numInstrs;
        struct instruction *instrs;
        int numPoints;
        int shovel;
        int X;
};

void printInstr(struct instruction instr) {
        if (instr.valid) {
                printf("%d ", instr.point);
                if (instr.type == IMMEDIATE) {
                        printf("at %d, %d\n", instr.pos.x, instr.pos.y);
                } else if (instr.type == OFFSET) {
                        printf("is %d, %d from %d\n",
                                        instr.offset.x, instr.offset.y, instr.offsetPoint);
                } else {
                        printf("between %d and %d\n", instr.point1, instr.point2);
                }
        } else {
                printf("Unknown\n");
        }
}

void printPoint(struct point points[], bool printInstrs, int point) {
        struct point p = points[point];
        printf("Point %d at ", point);
        if (p.found) {
                printf("(%d, %d) ", p.pos.x, p.pos.y);
        } else {
                printf("Unknown ");
        }
        if (printInstrs) {
                printf("With Instruction:\n");
                tal_for(p.instrs, i) {
                        printf("\t\t");
                        printInstr(p.instrs.array[i]);
                }
                printf("\tRelated Instructions:\n");
                tal_for(p.related, i) {
                        printf("\t\t");
                        printInstr(p.related.array[i]);
                }
        } else {
                printf("\n");
        }
        printf("\n");
}

void printPoints(int numPoints, struct point points[], bool printInstrs) {
        for (int i = 0; i < numPoints; i++) {
                printPoint(points, printInstrs, i);
        }
}

int getPoint(hashtable *ht, char *pointStr) {
        static int numPoints = 0;
        ht_entry *pointEntry = ht_find(ht, pointStr);
        if (pointEntry == NULL) {
                ht_add(ht, pointStr, &numPoints);
                numPoints++;
                return numPoints-1;
        } else {
                return *(int*)pointEntry->item;
        }
}

ivec2 findPoint(struct point points[], int pointId) {
        struct point *p = &points[pointId];

        if (!p->instr.valid) {
                return (ivec2){{-1, -1}};
        }

        // Point already found
        if (p->found) {
                return p->pos;
        }

        // Instruction types
        if (p->instr.type == IMMEDIATE) {
                p->pos = p->instr.pos;
                p->found = true;
        } else if (p->instr.type == OFFSET) {
                ivec2 offPoint = findPoint(points, p->instr.offsetPoint);
                if (offPoint.x == -1) {
                        return offPoint;
                }

                p->pos = ivec2Add(offPoint, p->instr.offset);
                p->found = true;
        } else if (p->instr.type == BETWEEN) {
                ivec2 point1 = findPoint(points, p->instr.point1);
                ivec2 point2 = findPoint(points, p->instr.point2);
                if (point1.x == -1 || point2.x == -1) {
                        return (ivec2){{-1, -1}};
                }

                p->pos.x = (point1.x + point2.x) / 2;
                p->pos.y = (point1.y + point2.y) / 2;

                p->found = true;
        }

        return p->pos;
}

complex ivec2ToComplex(ivec2 v) {
        return (complex){(double)v.x, (double)v.y};
}

bool complexEq(complex a, complex b) {
        const double e = 0.00001;
        return (fabs(a.r - b.r) < e) && (fabs(a.i - b.i) < e);
}

complex complexSubtract(complex a, complex b) {
        return (complex){a.r - b.r, a.i - b.i};
}

complex complexMultiply(complex a, complex b) {
        complex prod;
        prod.r = (a.r * b.r) - (a.i * b.i);
        prod.i = (a.r * b.i) + (a.i * b.r);
        return prod;
}

complex complexDivide(complex num, complex den) {
        complex quo;
        quo.r = ((num.r * den.r) + (num.i * den.i)) / ((den.r * den.r) + (den.i * den.i));
        quo.i = ((num.i * den.r) - (num.r * den.i)) / ((den.r * den.r) + (den.i * den.i));
        return quo;
}

void gaussianElimination(ivec2 size, complex matrix[][size.x], int pivRow) {
        const complex zero = {0.0, 0.0};
        // Find pivot and coefficent
        int pivCol = 0;
        complex coeff = {0};
        for (int col = 0; col < size.x; col++) {
                if (!complexEq(matrix[pivRow][col], zero)) {
                        pivCol = col;
                        coeff = matrix[pivRow][col];
                        break;
                }
        }

        // Normalize row from coefficent
        for (int col = 0; col < size.x; col++) {
                matrix[pivRow][col] = complexDivide(matrix[pivRow][col], coeff);
        }

        // Eliminate pivot variable from all other rows
        for (int row = 0; row < size.y; row++) {
                if (row == pivRow) { continue; }
                if (complexEq(matrix[row][pivCol], zero)) { continue; }
                complex factor = matrix[row][pivCol];
                if (factor.r == 0) { printf("%d, %d - ERROR!!!!!AAAAAGGGGHHHHHH\n", pivRow, pivCol); }
                for (int col = 0; col < size.x; col++) {
                        complex prod = complexMultiply(matrix[pivRow][col], factor);
                        matrix[row][col] = complexSubtract(matrix[row][col], prod);
                }
        }
}

void part1(struct input *input) {
        int numInstrs = input->numInstrs;
        struct instruction *instrs = input->instrs;
        int numPoints = input->numPoints;
        int shovel = input->shovel;

        struct point points[numPoints];
        memset(points, 0, numPoints * sizeof(struct point));

        for (int i = 0; i < numInstrs; i++) {
                // printInstr(instrs[i]);
                points[instrs[i].point].instr = instrs[i];
        }
        // printPoints(numPoints, points, true);
        
        ivec2 shovelPos = findPoint(points, shovel);
        printf("Part 1: Shovel at %d,%d\n\n", shovelPos.x, shovelPos.y);
}

void part2(struct input *input) {
        int numInstrs = input->numInstrs;
        struct instruction *instrs = input->instrs;
        int numPoints = input->numPoints;
        int shovel = input->shovel;
        int X = input->X;

        // Gaussian elimination
        ivec2 size = {{numPoints + 1, numInstrs}};
        complex (*matrix)[size.x] = (complex(*)[size.x])calloc(size.x * size.y, sizeof(complex));
        for (int i = 0; i < numInstrs; i++) {
                struct instruction instr = instrs[i];
                if (instr.type == IMMEDIATE) {
                        matrix[i][instr.point].r = 1.0;
                        matrix[i][numPoints] = ivec2ToComplex(instr.pos);
                } else if (instr.type == OFFSET) {
                        matrix[i][instr.point].r = 1.0;
                        matrix[i][instr.offsetPoint].r = -1.0;
                        matrix[i][numPoints] = ivec2ToComplex(instr.offset);
                } else { // if (instr.type == BETWEEN)
                        matrix[i][instr.point].r = 2.0;
                        matrix[i][instr.point1].r = -1.0;
                        matrix[i][instr.point2].r = -1.0;
                }
        }

        for (int i = 0; i < numInstrs; i++) {
                gaussianElimination(size, matrix, i);
        }

        complex XPos = {0};
        for (int row = 0; row < size.y; row++) {
                if (complexEq(matrix[row][X], (complex){1.0, 0.0})) {
                        XPos = matrix[row][size.x-1];
                        break;
                }
        }

        printf("Part 2: X at %.0f,%.0f\n", XPos.r, XPos.i);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        input.numInstrs = ll->length;
        input.instrs = malloc(input.numInstrs * sizeof(struct instruction));

        hashtable ht = ht_create(0, getLongestLine(ll), sizeof(int), md5_hash, str_cmp);

        llNode *cur = ll->head;
        for (int i = 0; i < ll->length; i++) {
                char *str = (char*)cur->data;
                struct instruction instr = {0};
                instr.valid = true;

                char *tok = strtok(str, " ");
                instr.point = getPoint(&ht, tok);

                strtok(NULL, " ");
                tok = strtok(NULL, " ,");
                if (tok[0] == 'a') {
                        instr.type = IMMEDIATE;
                        instr.pos.x = strtol(strtok(NULL, ","), NULL, 10);
                        instr.pos.y = strtol(strtok(NULL, ","), NULL, 10);
                } else if (tok[0] == 'b') {
                        instr.type = BETWEEN;
                        instr.point1 = getPoint(&ht, strtok(NULL, " "));
                        strtok(NULL, " ");
                        instr.point2 = getPoint(&ht, strtok(NULL, " "));
                } else {
                        instr.type = OFFSET;
                        for (int i = 0; i < 2; i++) {
                                if (tok[0] == '+') {
                                        tok += 1;
                                }
                                instr.offset.raw[i] = strtol(tok, NULL, 10);
                                tok = strtok(NULL, " ,");
                        }
                        instr.offsetPoint = getPoint(&ht, strtok(NULL, " "));
                }

                input.instrs[i] = instr;

                cur = cur->next;
        }

        input.numPoints = ht.size;
        ht_entry *shovelEntry = ht_find(&ht, "SHOVEL");
        input.shovel = *(int*)shovelEntry->item;
        ht_entry *xEntry = ht_find(&ht, "X");
        input.X = *(int*)xEntry->item;

        ht_free(&ht);
        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2026/Day07.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2026/Day07.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2026/Day07.txt";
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


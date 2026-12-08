/*************************************************
 *File----------src/2015/Day07.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 01, 2026 08:14:39 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/linkedlist.h"
#include "../util/inputFile.h"
#include "../util/util.h"
#include "../util/vector.h"
#include "../util/talist.h"

#define INPUT_BUFFER_SIZE 1024
#define NUM_WIRES 730 // 27 x 27 + 1

enum gateType {
        ASSIGN,
        AND,
        OR,
        LSHIFT,
        RSHIFT,
        NOT
};

struct wire {
        char name[3];
        u16 value;
        int sourceId;
};

struct gate {
        struct wire *inputs[2];
        struct wire *output;
        enum gateType type;
};

struct input {
        int numGates;
        struct gate *gates;
};


void wireStr(char str[], struct wire *wire) {
        if (wire == NULL) {
                str[0] = '\0';
                return;
        }
        if (strlen(wire->name) == 0) {
                sprintf(str, "%u", wire->value);
        } else {
                sprintf(str, "%s", wire->name);
        }
}

void printGates(int numGates, struct gate gates[]) {
        for (int i = 0; i < numGates; i++) {
                struct gate g = gates[i];
                char in1[6];
                char in2[6];
                char out[6];
                wireStr(in1, g.inputs[0]);
                wireStr(in2, g.inputs[1]);
                wireStr(out, g.output);
                switch (g.type) {
                case ASSIGN:
                        printf("%d: %s -> %s\n", i, in1, out);
                        break;
                case AND:
                        printf("%d: %s & %s -> %s\n", i, in1, in2, out);
                        break;
                case OR:
                        printf("%d: %s | %s -> %s\n", i, in1, in2, out);
                        break;
                case LSHIFT:
                        printf("%d: %s << %s -> %s\n", i, in1, in2, out);
                        break;
                case RSHIFT:
                        printf("%d: %s >> %s -> %s\n", i, in1, in2, out);
                        break;
                case NOT:
                        printf("%d: ~%s -> %s\n", i, in1, out);
                        break;
                }
        }
}

u16 wireToId(char *wire) {
        if (isDigit(wire[0])) {
                return 0;
        }
        u16 id = 0;
        id += (wire[0] - 'a') + 1;
        if (strlen(wire) > 1) {
                id *= 27;
                id += (wire[1] - 'a') + 1;
        }
        return id;
}

struct wire* getWire(char *wireName, struct wire *wires[]) {
        int id = wireToId(wireName);
        if (id == 0) {
                // Immediate value
                struct wire *wire = calloc(1, sizeof(struct wire));
                wire->value = strtol(wireName, NULL, 10);
                return wire;
        }

        if (wires[id] == NULL) {
                wires[id] = calloc(1, sizeof(struct wire));
                wires[id]->name[0] = wireName[0];
                wires[id]->name[1] = wireName[1];
                wires[id]->value = 0;
                return wires[id];
        } else {
                return wires[id];
        }
}

void getWireValue(struct gate gates[], struct wire *wire) {
        if (wire->value != 0) {
                return;
        }

        struct gate gate = gates[wire->sourceId];
        u16 in1 = 0;
        u16 in2 = 0;
        getWireValue(gates, gate.inputs[0]);
        in1 = gate.inputs[0]->value;
        if (gate.type != ASSIGN && gate.type != NOT) {
                getWireValue(gates, gate.inputs[1]);
                in2 = gate.inputs[1]->value;
        }

        switch (gate.type) {
        case ASSIGN:
                wire->value = in1;
                break;
        case AND:
                wire->value = in1 & in2;
                break;
        case OR:
                wire->value = in1 | in2;
                break;
        case LSHIFT:
                wire->value = in1 << in2;
                break;
        case RSHIFT:
                wire->value = in1 >> in2;
                break;
        case NOT:
                wire->value = ~in1;
                break;
        }
}

void part1(struct input *input) {
        int numGates = input->numGates;
        struct gate *gates = input->gates;
        // printGates(numGates, gates);

        // Assign all wires with their source gate and get wire a
        struct wire *aWire;
        for (int i = 0; i < numGates; i++) {
                struct wire *w = gates[i].output;
                w->sourceId = i;
                if (strcmp(w->name, "a") == 0) {
                        aWire = w;
                }
        }

        // Find wire a's final value
        getWireValue(gates, aWire);

        printf("Part 1: wire a = %u\n\n", aWire->value);
}

void part2(struct input *input) {
        int numGates = input->numGates;
        struct gate *gates = input->gates;
        // printGates(numGates, gates);

        // Find wires a and b
        struct wire *aWire;
        struct wire *bWire;
        for (int i = 0; i < numGates; i++) {
                struct wire *w = gates[i].output;
                if (strcmp(w->name, "a") == 0) {
                        aWire = w;
                }
                if (strcmp(w->name, "b") == 0) {
                        bWire = w;
                }
        }

        // Save wire a's value, reset all wires, and assign wire b with that value
        u16 value = aWire->value;
        for (int i = 0; i < numGates; i++) {
                struct wire *w = gates[i].output;
                w->value = 0;
        }
        bWire->value = value;

        // Find wire a's final value
        getWireValue(gates, aWire);

        printf("Part 2: wire a = %u\n", aWire->value);
}

struct input parseInput(llist *ll) {
        struct input input = {0};
        int numGates = ll->length;
        input.numGates = numGates;
        input.gates = malloc(numGates * sizeof(struct gate));

        struct wire *wires[NUM_WIRES] = {0};

        int i = 0;
        for (llNode *cur = ll->head; cur != NULL; cur = cur->next) {
                char *str = (char*)cur->data;
                int numWords = wordCount(str);
                char *words[numWords];
                splitLine(str, words, numWords);

                int word = 0;
                struct gate *gate = &input.gates[i++];
                // Not gate
                if (words[0][0] == 'N') {
                        gate->type = NOT;
                        gate->inputs[0] = getWire(words[1], wires);
                        gate->inputs[1] = NULL;
                        gate->output = getWire(words[3], wires);
                        continue;
                }
                
                gate->inputs[0] = getWire(words[0], wires);
                // Assignment
                if (words[1][0] == '-') {
                        gate->type = ASSIGN;
                        gate->inputs[1] = NULL;
                        gate->output = getWire(words[2], wires);
                        continue;
                } else if (words[1][0] == 'A') {
                        gate->type = AND;
                } else if (words[1][0] == 'O') {
                        gate->type = OR;
                } else if (words[1][0] == 'L') {
                        gate->type = LSHIFT;
                } else if (words[1][0] == 'R') {
                        gate->type = RSHIFT;
                }
                gate->inputs[1] = getWire(words[2], wires);
                gate->output = getWire(words[4], wires);
        }

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day07.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day07.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day07.txt";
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


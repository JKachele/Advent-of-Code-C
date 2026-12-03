/*************************************************
 *File----------src/2015/Day19.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Thursday Dec 03, 2026 08:06:39 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024
#define NUM_IDS 729

typedef tal(int) talint;
typedef tal(talint) talint2d;
typedef tal(ivec2) talivec2;

struct rule {
        int input;
        talint output;
};
typedef tal(struct rule) talrule;

struct input {
        talrule rules2;
        talint molecule;
};

void printMolecule(talint mol) {
        printf("( ");
        tal_for(mol, i) {
                printf("%d ", mol.array[i]);
        }
        printf(")\n");
}

void printRules(int numRules, struct rule rules[]) {
        for (int i = 0; i < numRules; i++) {
                printf("%d -> ", rules[i].input);
                printMolecule(rules[i].output);
        }
}

talint talintCopy(talint arr) {
        talint copy = tal_init();
        tal_allocate(copy, arr.length);
        tal_for(arr, i) {
                tal_add(copy, arr.array[i]);
        }
        return copy;
}

bool talintEq(talint a, talint b) {
        if (a.length != b.length) {
                return false;
        }
        for (size_t i = 0; i < a.length; i++) {
                if (a.array[i] != b.array[i]) {
                        return false;
                }
        }
        return true;
}

void addIfUnique(talint2d *list, talint *mol) {
        tal_for(*list, i) {
                if (talintEq(list->array[i], *mol)) {
                        tal_destroy(*mol);
                        return;
                }
        }
        tal_add(*list, *mol);
}

void freeMem(talint2d *molecules, talrule rules[]) {
        tal_for(*molecules, i) {
                tal_destroy(molecules->array[i]);
        }
        tal_destroy(*molecules);
        for (int i = 0; i < NUM_IDS; i++) {
                if (rules[i].length > 0) {
                        tal_destroy(rules[i]);
                }
        }
}

int atomToId(char *atom) {
        // Electrons will have id 0
        if (atom[0] == 'e') {
                return 0;
        }
        // Atoms are either 1 upper-case or an upper-case and a lower-case letter
        int id = (atom[0] - 'A') + 1;   // 'A' = 1, 'Z' = 26
        if (atom[1] >= 'a' && atom[1] <= 'z') {
                id *= 27;
                id += atom[1] - 'a';
        }
        return id;
}

talint parseMolecule(char *molecule) {
        talint output = tal_init();
        while (*molecule != '\0') {
                int id = atomToId(molecule);
                tal_add(output, id);
                if (id >= 27) {
                        molecule += 2;
                } else {
                        molecule++;
                }
        }
        return output;
}

void replaceAtom(talint *mol, int index, struct rule rule) {
        // Replace atom with first atom in output
        tal_set(*mol, index, rule.output.array[0]);

        // Insert remaining atoms in output
        for (u64 i = 1; i < rule.output.length; i++) {
                index++;
                tal_insert(*mol, index, rule.output.array[i]);
        }
}


void part1(struct input *input) {
        talrule rules = input->rules2;
        talint inMolecule = input->molecule;
        // printRules(numRules, rules);
        // printMolecule(inMolecule);

        // Put rules into hashtable indexed on input
        talrule ruleTable[NUM_IDS] = {0};
        tal_for(rules, i) {
                tal_add(ruleTable[rules.array[i].input], rules.array[i]);
        }

        // List of all created molecules
        talint2d molecules = tal_init();

        // For each atom in input molecule, replace using all rules for tha atom.
        // Check if the new molecule is unique and add to list
        tal_for(inMolecule, i) {
                int atom = inMolecule.array[i];
                talrule atomRules = ruleTable[atom];
                tal_for(atomRules, j) {
                        struct rule rule = atomRules.array[j];
                        talint copy = talintCopy(inMolecule);
                        replaceAtom(&copy, i, rule);
                        addIfUnique(&molecules, &copy);
                }
        }

        printf("Part 1: Num Molecules = %lu\n\n", molecules.length);
        freeMem(&molecules, ruleTable);
}

void part2(struct input *input) {
        talint medicine = input->molecule;

        // Using solution from https://www.reddit.com/r/adventofcode/s/V9EExPrhRH
        int rn = atomToId("Rn");
        int ar = atomToId("Ar");
        int y = atomToId("Y");

        int numRnAr = 0;
        int numY = 0;
        tal_for(medicine, i) {
                int atom = medicine.array[i];
                if (atom == y) {
                        numY++;
                } else if (atom == rn || atom == ar) {
                        numRnAr++;
                }
        }

        int numSteps = medicine.length - numRnAr - (2 * numY) - 1;

        printf("Part 2: Steps = %d\n", numSteps);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        llNode *cur = ll->head;
        for (int i = 0; i < ll->length - 2; i++) {
                char *str = (char*)cur->data;
                struct rule rule = {0};

                rule.input = atomToId(strtok(str, " "));
                strtok(NULL, " ");

                char *output = strtok(NULL, "");
                rule.output = parseMolecule(output);
                tal_add(input.rules2, rule);

                cur = cur->next;
        }

        input.molecule = parseMolecule((char*)ll->tail->data);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day19.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day19.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day19.txt";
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

/* Attempt at using the CYK Parsing algorithm

void addOption(talivec2 *options, ivec2 option) {
        tal_for(*options, i) {
                ivec2 *cur = &options->array[i];
                if (cur->a == option.a) {
                        if (cur->b > option.b) {
                                cur->b = option.b;
                        }
                        return;
                }
        }
        tal_add(*options, option);
}

talint findRules(talrule rules, talint atoms) {
        talint ruleInputs = tal_init();
        tal_for(rules, i) {
                struct rule r = rules.array[i];
                if (talintEq(r.output, atoms)) {
                        tal_add(ruleInputs, r.input);
                }
        }
        return ruleInputs;
}

void getCombs(talivec2 *combs, talrule rules, talivec2 layer[], int cell, talivec2 cur, int len) {
        if ((int)cur.length == len) {
                // Get atom list and the number ov moves to get this combination
                talint atoms = tal_init();
                int maxMoves = 0;
                tal_for(cur, i) {
                        tal_add(atoms, cur.array[i].a);
                        if (cur.array[i].b > maxMoves) {
                                maxMoves = cur.array[i].b;
                        }
                }

                // Find all the possible atoms that would make this combination
                // Add options to list
                talint inputs = findRules(rules, atoms);
                tal_for(inputs, i) {
                        ivec2 option = {{inputs.array[i], maxMoves + 1}};
                        addOption(combs, option);
                }

                return;
        }

        tal_for(layer[cell], i) {
                ivec2 opp = layer[cell].array[i];
                tal_add(cur, opp);
                getCombs(combs, rules, layer, cell+1, cur, len);
                tal_pop_back(cur);
        }
}

talivec2 cellOptions(talrule rules, int numLayers, talivec2 *layers[numLayers],
                int maxDepth, int layer, int cell) {
        talivec2 options = tal_init();

        for (int l = layer-1; l >= 0; l--) {
                if (layer - l >= maxDepth) { break; }
                getCombs(&options, rules, layers[l], cell, (talivec2){0}, (layer - l) + 1);
        }

        return options;
}

// CYK Algorithm
int findPath(talint medicine, talrule rules, int maxDepth) {
        int numLayers = medicine.length;
        talivec2 *layers[numLayers];
        for (int i = 0; i < numLayers; i++) {
                layers[i] = calloc(medicine.length - i, sizeof(talivec2));
        }

        // Populate first layer
        tal_for(medicine, i) {
                ivec2 v = {{medicine.array[i], 0}};
                tal_add(layers[0][i], v);
        }

        // Each cell in a layer is a combination of the 2 cells 1 layer below and
        // the 3 cells 2 layers below and so on, the number of moves for an option is the
        // largest of the moves of the cells used plus 1
        for (int l = 1; l < numLayers; l++) {
                for (int i = 0; i < numLayers - l; i++) {
                        layers[l][i] = cellOptions(rules, numLayers, layers, maxDepth, l, i);
                }
        }

        return 0;
}
*/


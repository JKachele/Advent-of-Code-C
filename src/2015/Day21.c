/*************************************************
 *File----------src/2015/Day21.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Friday Dec 04, 2026 10:46:41 EST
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

struct input {
        int bossHP;
        int bossDmg;
        int bossAmr;
        ivec3 boss;
};

const int NumWepons = 5;
const ivec2 Wepons[5] = {
        {{8,  4}},
        {{10, 5}},
        {{25, 6}},
        {{40, 7}},
        {{74, 8}}
};

const int NumArmor = 6;
const ivec2 Armor[6] = {
        {{0,   0}},
        {{13,  1}},
        {{31,  2}},
        {{53,  3}},
        {{75,  4}},
        {{102, 5}}
};

const int NumRings = 7;
const ivec3 Rings[7] = {
        {{0,   0, 0}},
        {{25,  1, 0}},
        {{50,  2, 0}},
        {{100, 3, 0}},
        {{20,  0, 1}},
        {{40,  0, 2}},
        {{80,  0, 3}}
};

bool winFight(ivec3 player, ivec3 boss) {
        // {HP, Damage, Armor}
        // Attacks are always at least 1
        int playerAttack = player.b - boss.c;
        if (playerAttack <= 0) { playerAttack = 1; }
        int bossAttack = boss.b - player.c;
        if (bossAttack <= 0) { bossAttack = 1; }

        // Calculate rounds needed to kill boss or player
        int bossRounds = boss.a / playerAttack; 
        if (boss.a % playerAttack != 0) {
                bossRounds++;
        }
        int playerRounds = player.a / bossAttack; 
        if (player.a % bossAttack != 0) {
                playerRounds++;
        }

        // If player can last at least as many as the boss, the player wins
        return playerRounds >= bossRounds;
}

// Returns negative cost if lost
int loadoutCost(int w, int a, int r1, int r2, ivec3 boss) {
        const int StartHP = 100;
        ivec3 player = {{StartHP, 0, 0}};
        // printf("%d, %d, %d, %d\n", w, a, r1, r2);

        // Pick weapon
        int cost = Wepons[w].a;
        player.b = Wepons[w].b;

        // Pick Armor
        cost += Armor[a].a;
        player.c = Armor[a].b;

        // Pick Rings
        cost += Rings[r1].a;
        player.b += Rings[r1].b;
        player.c += Rings[r1].c;
        cost += Rings[r2].a;
        player.b += Rings[r2].b;
        player.c += Rings[r2].c;

        if (winFight(player, boss)) {
                return cost;
        } else {
                return -cost;
        }
}

void part1(struct input *input) {
        ivec3 boss = input->boss;

        int minCostWin = INT32_MAX;
        int maxCostLose = 0;
        for (int w = 0; w < NumWepons; w++) {
                for (int a = 0; a < NumArmor; a++) {
                        for (int r1 = 0; r1 < NumRings-1; r1++) {
                                for (int r2 = r1; r2 < NumRings; r2++) {
                                        if (r1 != 0 && r2 == r1) { continue; }
                                        int cost = loadoutCost(w, a, r1, r2, boss);
                                        if (cost >= 0 && cost < minCostWin) {
                                                minCostWin = cost;
                                        } else if (cost < 0) {
                                                cost *= -1;
                                                if (cost > maxCostLose) {
                                                        maxCostLose = cost;
                                                }
                                        }
                                }
                        }
                }
        }

        printf("Part 1: Minimum cost to win = %d\n\n", minCostWin);
        printf("Part 2: Maximum cost to Lose = %d\n", maxCostLose);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;
        input.boss.a = strtol(str + 12, NULL, 10);
        str = (char*)ll->head->next->data;
        input.boss.b = strtol(str + 8, NULL, 10);
        str = (char*)ll->tail->data;
        input.boss.c = strtol(str + 7, NULL, 10);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day21.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day21.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
        } else {
                char *file = "assets/inputs/2015/Day21.txt";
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
        printf("Execution Time (ms) - Input Parse: %f, Part1/2: %f, Total: %f\n", 
                        parseTime, pt1Time, totalTime);

        return 0;
}


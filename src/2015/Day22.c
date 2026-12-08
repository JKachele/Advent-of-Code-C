/*************************************************
 *File----------src/2015/Day22.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Tuesday Dec 08, 2026 09:49:11 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../util/util.h"

#define INPUT_BUFFER_SIZE 1024
#define NUM_SPELLS 5

enum type {
        MISSILE,
        DRAIN,
        SHIELD,
        POISON,
        RECHARGE
};

struct spell {
        enum type type;
        int cost;
        bool effect;
        union {
                int turns;
                int heal;
        };
        union {
                int damage;
                int armor;
                int mana;
        };
};

struct player {
        int hp;
        int mana;
        int manaSpent;
        int spells[NUM_SPELLS];
};

struct state {
        struct player player;
        int bossHP;
        struct state *next;
};

struct queue {
        int len;
        struct state *head;
        struct state *tail;
};

struct input {
        int bossHP;
        int bossDmg;
};

const struct spell SPELLS[NUM_SPELLS] = {
        {.type=MISSILE,  .cost=53,  .effect=false, .heal=0,  .damage=4},
        {.type=DRAIN,    .cost=73,  .effect=false, .heal=2,  .damage=2},
        {.type=SHIELD,   .cost=113, .effect=true,  .turns=6, .armor=7},
        {.type=POISON,   .cost=173, .effect=true,  .turns=6, .damage=3},
        {.type=RECHARGE, .cost=229, .effect=true,  .turns=5, .mana=101},
};

int PlayerHP = 50;
int PlayerMana = 500;

struct state queuePopFront(struct queue *queue) {
        struct state front = *queue->head;
        free(queue->head);
        queue->head = front.next;
        queue->len--;
        if (queue->len == 0) {
                queue->tail = NULL;
        }
        return front;
}

void queueAdd(struct queue *queue, struct state state) {
        struct state *toAdd = malloc(sizeof(struct state));
        *toAdd = state;
        toAdd->next = NULL;
        if (queue->len > 0) {
                queue->tail->next = toAdd;
                queue->tail = toAdd;
        } else {
                queue->head = toAdd;
                queue->tail = toAdd;
        }
        queue->len++;
}

void applyEffects(struct state *state) {
        for (int i = 2; i < NUM_SPELLS; i++) {
                if (state->player.spells[i] == 0) { continue; }
                if (i == POISON) {
                        state->bossHP -= SPELLS[i].damage;
                } else if (i == RECHARGE) {
                        state->player.mana += SPELLS[i].mana;
                }
                state->player.spells[i]--;
        }
}

int leastManaWin(struct player player, int bossHP, int bossDmg, bool hardMode) {
        struct queue queue = {0};
        struct state initial = {player, bossHP, NULL};
        queueAdd(&queue, initial);

        int minMana = INT32_MAX;
        while (queue.len > 0) {
                struct state cur = queuePopFront(&queue);

                // Player turn
                if (hardMode) {
                        cur.player.hp--;
                        if (cur.player.hp <= 0) {
                                continue;
                        }
                }

                applyEffects(&cur);
                if (cur.bossHP <= 0) {
                        if (cur.player.manaSpent < minMana) {
                                minMana = cur.player.manaSpent;
                        }
                        continue;
                }

                // Select spell to cast
                for (int i = 0; i < NUM_SPELLS; i++) {
                        // Cant cast effect spell if effect is active
                        if (cur.player.spells[i] > 0) { continue; }
                        if (cur.player.mana < SPELLS[i].cost) { continue; }
                        struct state next = cur;
                        next.player.mana -= SPELLS[i].cost;
                        next.player.manaSpent += SPELLS[i].cost;
                        if (SPELLS[i].effect) {
                                next.player.spells[i] = SPELLS[i].turns;
                        } else {
                                next.bossHP -= SPELLS[i].damage;
                                next.player.hp += SPELLS[i].heal;
                        }

                        if (next.player.manaSpent > minMana) { continue; }

                        // Boss Turn
                        applyEffects(&next);
                        if (next.bossHP <= 0) {
                                if (next.player.manaSpent < minMana) {
                                        minMana = next.player.manaSpent;
                                }
                                continue;
                        }

                        // Boss attack
                        int armor = next.player.spells[SHIELD] > 0 ? SPELLS[SHIELD].armor : 0;
                        int damage = bossDmg - armor;
                        next.player.hp -= damage > 0 ? damage : 1;
                        if (next.player.hp <= 0) {
                                continue;
                        }

                        // Add state to queue
                        queueAdd(&queue, next);
                }
        }
        return minMana;
}

void part1(struct input *input) {
        int bossHP = input->bossHP;
        int bossDmg = input->bossDmg;

        struct player player = {0};
        player.hp = PlayerHP;
        player.mana = PlayerMana;
        
        int minManaSpent = leastManaWin(player, bossHP, bossDmg, false);

        printf("Part 1: Mana to Win = %d\n\n", minManaSpent);
}

void part2(struct input *input) {
        int bossHP = input->bossHP;
        int bossDmg = input->bossDmg;

        struct player player = {0};
        player.hp = PlayerHP;
        player.mana = PlayerMana;
        
        int minManaSpent = leastManaWin(player, bossHP, bossDmg, true);

        printf("Part 2: Mana to Win Hard Mode = %d\n", minManaSpent);
}

struct input parseInput(llist *ll) {
        struct input input = {0};

        char *str = (char*)ll->head->data;
        input.bossHP = strtol(str+12, NULL, 10);

        str = (char*)ll->tail->data;
        input.bossDmg = strtol(str+8, NULL, 10);

        return input;
}

int main(int argc, char *argv[]) {
        setvbuf(stdout, NULL, _IONBF, 0);
        printf("*----------------------------------------------------------------*\n");
        printf("Running Advent of Code 2015/Day22.c\n\n");
        clock_t begin = clock();
        llist *ll;
        if (argc > 1 && strcmp(argv[1], "TEST") == 0) {
                char *file = "assets/tests/2015/Day22.txt";
                ll = getInputFileLen(file, INPUT_BUFFER_SIZE);
                PlayerHP = 10;
                PlayerMana = 250;
        } else {
                char *file = "assets/inputs/2015/Day22.txt";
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


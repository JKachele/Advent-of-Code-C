/*************************************************
 *File----------src/util/hashset.h
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 16, 2026 13:47:23 EST
 *License-------GNU GPL-3.0
 ************************************************/
#ifndef HASHSET_H
#define HASHSET_H

#include <stdlib.h>
#include <stdbool.h>

typedef size_t (*hs_hash)(void *item, size_t item_size, size_t mod);
// cmp-> 1: first > second, 0: first == second, -1: first < second
typedef int (*hs_cmp)(void*, void*, size_t item_size);
typedef void (*item_free)(void*);

typedef struct hs_entry {
        void *item;
        struct hs_entry *next;
} hs_entry;

typedef struct hashset {
        size_t capacity;
        size_t size;
        size_t item_size;
        float load_factor;
        size_t threshold;
        hs_entry **table;
        hs_hash hash_fn;
        hs_cmp cmp_fn;
} hashset;

// Create a hashtable. If capacity = 0, default capacity = 16
hashset hs_create(size_t capacity, size_t item_size,
                hs_hash hash_fn, hs_cmp cmp_fn);

// Add an entry to the hashset. If already exists, returns HT_EXISTS
int hs_add(hashset *hs, void *item);

// Remove an entry from the hashset. If no entry is found, returns HT_ENTRY_NOT_FOUND
int hs_remove(hashset *hs, void *item);

// Returns entry in table, if no entry is found, returns NULL
bool hs_in_set(hashset *hs, void *item);

// Free hashset memory
void hs_free(hashset *hs);

void hs_freeAndFree(hashset *hs, item_free itemFree);

#endif


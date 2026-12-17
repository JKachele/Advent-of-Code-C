/*************************************************
 *File----------src/util/hashset.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Dec 16, 2026 14:17:56 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include "hashset.h"
#include "md5.h"
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>

static const hashset DefaultSet = {
        .capacity = 16,
        .size = 0,
        .item_size = 0,
        .load_factor = 0.75f,
        .threshold = 12,
        .table = NULL,
        .hash_fn = NULL,
        .cmp_fn = NULL
};

hashset hs_create(size_t capacity, size_t item_size,
                hs_hash hash_fn, hs_cmp cmp_fn) {
        assert(hash_fn != NULL);
        assert(cmp_fn != NULL);

        hashset hs = DefaultSet;

        if (capacity != 0) {
                hs.capacity = capacity;
                hs.threshold = (size_t)(capacity * hs.load_factor);
        }
        hs.item_size = item_size;
        hs.table = calloc(hs.capacity, sizeof(hs_entry*));
        hs.hash_fn = hash_fn;
        hs.cmp_fn = cmp_fn;
        return hs;
}

static void hs_rehash(hashset *hs) {
        // Make new hashtable with double capacity
        hashset new = *hs;
        new.capacity *= 2;
        new.threshold = (int)(new.capacity * new.load_factor);
        new.table = calloc(new.capacity, sizeof(hs_entry*));

        // For each entry, calculate new hash and insert into new table
        for (size_t i = 0; i < hs->capacity; i++) {
                hs_entry *cur = hs->table[i];
                while (cur != NULL) {
                        hs_entry *next = cur->next;
                        size_t hash = new.hash_fn(cur->item, hs->item_size, new.capacity);

                        if (new.table[hash] != NULL) {
                                cur->next = new.table[hash];
                        } else {
                                cur->next = NULL;
                        }
                        new.table[hash] = cur;

                        cur = next;
                }
        }

        // Free old table
        free(hs->table);
        *hs = new;
}

int hs_add(hashset *hs, void *item) {
        assert(hs != NULL && item != NULL);

        if (hs_in_set(hs, item)) {
                return 1;
        }

        if (hs->size >= hs->threshold) {
                hs_rehash(hs);
        }

        size_t hash = hs->hash_fn(item, hs->item_size, hs->capacity);
        hs_entry *newEntry = malloc(sizeof(hs_entry));
        newEntry->item = malloc(hs->item_size);
        memcpy(newEntry->item, item, hs->item_size);
        newEntry->next = NULL;

        if (hs->table[hash] != NULL) {
                newEntry->next = hs->table[hash];
        }
        hs->table[hash] = newEntry;
        hs->size++;
        return 0;
}

int hs_remove(hashset *hs, void *item) {
        assert(hs != NULL && item != NULL);

        size_t hash = hs->hash_fn(item, hs->item_size, hs->capacity);
        if (hs->table[hash] == NULL) { return 1; }

        hs_entry *prev = NULL;
        hs_entry *cur = hs->table[hash];
        while (cur != NULL) {
                if (hs->cmp_fn(cur->item, item, hs->item_size) == 0) {
                        if (prev == NULL) {
                                hs->table[hash] = cur->next;
                        } else {
                                prev->next = cur->next;
                        }
                        free(cur->item);
                        free(cur);
                        hs->size--;
                        return 0;
                }
                prev = cur;
                cur = cur->next;
        }
        return 1;
}

bool hs_in_set(hashset *hs, void *item) {
        assert(hs != NULL && item != NULL);

        size_t hash = hs->hash_fn(item, hs->item_size, hs->capacity);
        if (hs->table[hash] == NULL) { return false; }

        hs_entry *cur = hs->table[hash];
        while (cur != NULL) {
                if (hs->cmp_fn(cur->item, item, hs->item_size) == 0) {
                        return true;
                }
                cur = cur->next;
        }

        return false;
}

void hs_free(hashset *hs) {
        for (size_t i = 0; i < hs->capacity; i++) {
                if (hs->table[i] == NULL) { continue; }

                hs_entry *cur = hs->table[i];
                while (cur != NULL) {
                        hs_entry *next = cur->next;
                        free(cur->item);
                        free(cur);
                        cur = next;
                }
        }
        free(hs->table);
}

void hs_freeAndFree(hashset *hs, item_free itemFree) {
        for (size_t i = 0; i < hs->capacity; i++) {
                if (hs->table[i] == NULL) { continue; }

                hs_entry *cur = hs->table[i];
                while (cur != NULL) {
                        hs_entry *next = cur->next;
                        if (itemFree != NULL) { itemFree(cur->item); }
                        free(cur->item);
                        free(cur);
                        cur = next;
                }
        }
        free(hs->table);
}


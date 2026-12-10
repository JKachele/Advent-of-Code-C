/*************************************************
 *File----------hashtable.h
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Oct 14, 2026 09:34:14 EDT
 *License-------GNU GPL-3.0
 ************************************************/
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdlib.h>
#include <stdbool.h>

typedef size_t (*ht_hash)(const void *key, size_t mod);
typedef int (*ht_cmp)(const void*, const void*);
typedef void (*entry_free)(const void*);

typedef enum {
        HT_SUCCESS,
        HT_ENTRY_EXISTS,
        HT_ENTRY_NOT_FOUND
} ht_error;

typedef struct ht_entry {
        void *key;
        void *item;
        struct ht_entry *next;
} ht_entry;

typedef struct hashtable {
        size_t capacity;
        size_t size;
        size_t key_size;
        size_t item_size;
        float load_factor;
        size_t threshold;
        ht_entry **table;
        ht_hash hash_fn;
        ht_cmp cmp_fn;
} hashtable;

// Create a hashtable. If capacity = 0, default capacity = 16
hashtable ht_create(size_t capacity, size_t key_size, size_t item_size,
                ht_hash hash_fn, ht_cmp cmp_fn);

// Add an entry to the hashtable. If already exists, returns HT_EXISTS
ht_error ht_add(hashtable *ht, const void *key, void *item);

// Remove an entry from the hashtable. If no entry is found, returns HT_ENTRY_NOT_FOUND
ht_error ht_remove(hashtable *ht, const void *key);

// Returns entry in table, if no entry is found, returns NULL
ht_entry* ht_find(hashtable *ht, const void *key);

// Free hashtable memory
void ht_free(hashtable *ht);

// Free hashtable with callback functions to free key ad item memory
void ht_freeAndFree(hashtable *ht, entry_free keyFree, entry_free itemFree);

// String hash and compare functions
size_t md5_hash(const void *key, size_t ht_size);
int str_cmp(const void *a, const void *b);

#endif


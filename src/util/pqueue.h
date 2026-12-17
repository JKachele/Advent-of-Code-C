/*************************************************
 *File----------src/util/pqueue.h
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Thursday Dec 17, 2026 12:45:42 EST
 *License-------GNU GPL-3.0
 ************************************************/
#ifndef PQUEUE_H
#define PQUEUE_H

#include <stdlib.h>
#include <stdint.h>

typedef void (*pq_data_free)(void*);

typedef struct pq_entry {
        void *data;
        int64_t priority;
} pq_entry;

typedef struct pqueue {
        pq_entry *nodes;
        size_t size;
        size_t capacity;
        size_t data_size;
} pqueue;

pqueue pq_create(size_t capacity, size_t data_size);
int pq_push(pqueue *pq, void *data, int64_t priority);
void* pq_pop(pqueue *pq);
void pq_destroy(pqueue *pq);
void pq_destroyAndFree(pqueue *pq, pq_data_free freeFn);

#endif


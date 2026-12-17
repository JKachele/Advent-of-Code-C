/*************************************************
 *File----------src/util/pqueue.c
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Thursday Dec 17, 2026 12:45:44 EST
 *License-------GNU GPL-3.0
 ************************************************/

#include "pqueue.h"
#include <string.h>

pqueue pq_create(size_t capacity, size_t data_size) {
        pqueue pq = {0};
        pq.capacity = capacity > 0 ? capacity : 16;
        pq.size = 0;
        pq.nodes = malloc(pq.capacity * sizeof(pq_entry));
        pq.data_size = data_size;
        return pq;
}

static void swap(pq_entry *a, pq_entry *b) {
        pq_entry temp = *a;
        *a = *b;
        *b = temp;
}

static void shiftUp(pqueue *pq, size_t idx) {
        while (idx > 0) {
                size_t parent = (idx - 1) / 2;
                if (pq->nodes[idx].priority >= pq->nodes[parent].priority) {
                        break;
                }
                swap(&pq->nodes[idx], &pq->nodes[parent]);
                idx = parent;
        }
}

static void shiftDown(pqueue *pq, size_t idx) {
        for (;;) {
                size_t smallest = idx;
                size_t left  = 2 * idx + 1;
                size_t right = 2 * idx + 2;

                // Get the smallest child of idx
                if (left < pq->size && pq->nodes[left].priority < pq->nodes[smallest].priority) {
                        smallest = left;
                }
                if (right < pq->size && pq->nodes[right].priority < pq->nodes[smallest].priority) {
                        smallest = right;
                }

                // If smaller than both children, done moving
                if (smallest == idx) {
                        break;
                }

                // Swap with smallest child
                swap(&pq->nodes[idx], &pq->nodes[smallest]);
                idx = smallest;
        }
}

int pq_push(pqueue *pq, void *data, int64_t priority) {
        // Increase array size to fit new node
        if (pq->size == pq->capacity) {
                size_t newCap = pq->capacity * 2;
                pq_entry *newNodes = realloc(pq->nodes, newCap * sizeof(pq_entry));
                if (!newNodes) { return 1; }
                pq->nodes = newNodes;
                pq->capacity = newCap;
        }

        // Add new entry to end of array
        pq_entry *new = &pq->nodes[pq->size];
        new->data = malloc(pq->data_size);
        memcpy(new->data, data, pq->data_size);
        new->priority = priority;

        // Shift new entry up until in correct spot
        shiftUp(pq, pq->size);
        pq->size++;

        return 0;
}

void* pq_pop(pqueue *pq) {
        if (pq->size == 0) { return NULL; }

        // Get top entry
        pq_entry out = pq->nodes[0];

        // Move bottom entry to top and shift down until in correct spot
        pq->size--;
        if (pq->size > 0) {
                pq->nodes[0] = pq->nodes[pq->size];
                shiftDown(pq, 0);
        }

        return out.data;
}

void pq_destroy(pqueue *pq) {
    if (!pq) return;
    for (int i = 0; i < (int)pq->size; i++) {
            free(pq->nodes[i].data);
    }
    free(pq->nodes);
}

void pq_destroyAndFree(pqueue *pq, pq_data_free freeFn) {
    if (!pq) return;
    for (int i = 0; i < (int)pq->size; i++) {
            freeFn(pq->nodes[i].data);
            free(pq->nodes[i].data);
    }
    free(pq->nodes);
    free(pq);
}


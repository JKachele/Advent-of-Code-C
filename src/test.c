/*************************************************
 *File----------test
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Mar 20, 2024 16:22:38 EDT
 *License-------GNU GPL-3.0
 ************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "util/util.h"

typedef tal(lvec2) tallvec2;

struct range {
        int64 low;
        int64 high;
        int64 count;
};
typedef tal(struct range) talrange;

void addCount(tallvec2 *counts, int64 id, int64 count) {
        int low = 0;
        int high = counts->length-1;
        while (low <= high) {
                int mid = (low + high) / 2;
                lvec2 *cur = &counts->array[mid];
                if (cur->a == id) {
                        cur->b += count;
                        return;
                } else if (cur->a < id) {
                        low = mid + 1;
                } else { // if (cur->a > id)
                        high = mid - 1;
                }
        }
        lvec2 new = {{id, count}};
        tal_insert(*counts, low, new);
}

void combineRanges(talrange *ranges) {
        tallvec2 counts = tal_init();
        tal_for(*ranges, i) {
                struct range range = ranges->array[i];
                addCount(&counts, range.low, range.count);
                int64 high = (range.high == INT64_MAX) ? INT64_MAX : range.high + 1;
                addCount(&counts, high, -range.count);
        }
        ranges->length = 0;     // Effectivly erases the array

        int64 start = 0;
        int64 count = 0;
        tal_for(counts, i) {
                lvec2 cur = counts.array[i];
                if (count != 0) {
                        int64 high = (cur.a == INT64_MAX) ? INT64_MAX : cur.a - 1;
                        struct range new = {start, high, count};
                        tal_add(*ranges, new);
                }
                start = cur.a;
                count += cur.b;
        }
}

int main(int argc, char *argv[]) {
        printf("Hello, World!\n");

        talrange ranges = tal_init();
        struct range r1 = {1, 5, 100};
        struct range r2 = {3, 7, 200};
        tal_add(ranges, r1);
        tal_add(ranges, r2);

        combineRanges(&ranges);
        tal_for(ranges, i) {
                struct range r = ranges.array[i];
                printf("%ld, %ld, %ld\n", r.low, r.high, r.count);
        }

        int64 min = INT64_MIN;
        int64 max = INT64_MAX;
        printf("%ld\n%ld\n", min, max);
        min = -min;
        max = -max;
        printf("%ld\n%ld\n", min, max);

        return 0;
}


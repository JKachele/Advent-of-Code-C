/*************************************************
 *File----------util.h
 *Project-------Advent-of-Code-C
 *Author--------Justin Kachele
 *Created-------Wednesday Apr 17, 2024 08:13:18 EDT
 *License-------GNU GPL-3.0
 ************************************************/
#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "linkedlist.h"
#include "inputFile.h"
#include "vector.h"
#include "talist.h"
#include "quicksort.h"
#include "hashtable.h"
#include "hashset.h"
#include "pqueue.h"
#include "md5.h"

/* #define max(a,b) \
    ({ __typeof__(a) _a = (a); \
    __typeof__(b) _b = (b); \
    _a > _b ? _a : _b; })

#define min(a,b) \
    ({ __typeof__(a) _a = (a); \
    __typeof__(b) _b = (b); \
    _a < _b ? _a : _b; })
*/

// Nested For Loops
#define MAKE_LOOP_1(i, mi)  for(int i = 0; i < mi; i++)
#define MAKE_LOOP_2(i, mi, ...) MAKE_LOOP_1(i, mi) MAKE_LOOP_1(__VA_ARGS__)
#define MAKE_LOOP_3(i, mi, ...) MAKE_LOOP_1(i, mi) MAKE_LOOP_2(__VA_ARGS__)
#define MAKE_LOOP_4(i, mi, ...) MAKE_LOOP_1(i, mi) MAKE_LOOP_3(__VA_ARGS__)
// etc.
#define MAKE_LOOP_N(_8, _7, _6, _5, _4, _3, _2, _1, N, ...) MAKE_LOOP_##N
#define MAKE_LOOP(...) MAKE_LOOP_N(__VA_ARGS__, 4,4,3,3,2,2,1,1)(__VA_ARGS__)

typedef unsigned int uint;
typedef unsigned long ulong;

typedef int8_t int8;
typedef uint8_t uint8;
typedef uint8_t u8;
typedef int16_t int16;
typedef uint16_t uint16;
typedef uint16_t u16;
typedef int32_t int32;
typedef uint32_t uint32;
typedef uint32_t u32;
typedef int64_t int64;
typedef uint64_t uint64;
typedef uint64_t u64;

typedef int8_t s8;
typedef uint8_t u8;
typedef int16_t s16;
typedef uint16_t u16;
typedef int32_t s32;
typedef uint32_t u32;
typedef int64_t s64;
typedef uint64_t u64;

// typedef enum {
//         NORTH,
//         EAST,
//         SOUTH,
//         WEST
// } direction;

int wordCount(char *str);
void splitLine(char *line, char *words[], int numWords);
void freeWords(char *words[], int numWords);

int hammingWeight(uint64 x);
bool isDigit(char c);
void printInt(void *data);
void printLong(void *data);
int64 gcd(int64 n1, int64 n2);
int64 lcm(int64 n1, int64 n2);
int64_t ipow(int64_t base, uint8_t exp);
uint64 computeHash(char const *input);
u32 FNV(const char *key, u32 h);


#endif


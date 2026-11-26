#ifndef KNAPSACK_INSTANCE_H
#define KNAPSACK_INSTANCE_H

#include "knapsack.h"

#define KNAPSACK_CAPACITY UINT64_C(50)

static const Item KNAPSACK_ITEMS[] = {
    { .peso = 12, .valor = 75 },
    { .peso = 18, .valor = 42 },
    { .peso = 16, .valor = 91 },
    { .peso = 27, .valor = 130 },
    { .peso = 9, .valor = 35 },
    { .peso = 34, .valor = 122 },
    { .peso = 21, .valor = 108 },
    { .peso = 45, .valor = 180 },
    { .peso = 14, .valor = 64 },
    { .peso = 39, .valor = 155 },
    { .peso = 25, .valor = 97 },
    { .peso = 49, .valor = 210 },
    { .peso = 31, .valor = 116 },
    { .peso = 7, .valor = 28 },
    { .peso = 43, .valor = 167 },
    { .peso = 20, .valor = 89 },
    { .peso = 47, .valor = 230 },
    { .peso = 11, .valor = 53 },
    { .peso = 36, .valor = 141 },
    { .peso = 29, .valor = 104 },
    { .peso = 48, .valor = 196 },
    { .peso = 15, .valor = 71 },
    { .peso = 33, .valor = 128 },
    { .peso = 24, .valor = 93 },
    { .peso = 41, .valor = 174 },
};

#define KNAPSACK_ITEM_COUNT \
    ((int)(sizeof(KNAPSACK_ITEMS) / sizeof(KNAPSACK_ITEMS[0])))

#endif

#ifndef TEST_DATA_H
#define TEST_DATA_H

#include <stdint.h>

typedef struct {
    uint64_t a, b, c;
} EqCase;

static const uint64_t gcd_cases[][2] = {
    {48, 18}, {17, 13}, {0, 5}, {270, 192}
};

static const uint64_t spd_cases[] = {2, 15, 17, 91, 1};
static const uint64_t phi_cases[] = {1, 2, 9, 10, 36};
static const EqCase dio_cases[] = {
    {7, 5, 1}, {6, 9, 3}, {4, 6, 5}, {10, 4, 6}
};

#endif

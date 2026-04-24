#ifndef JP_TYPES_H
#define JP_TYPES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int has_solution;
    uint64_t x;
    uint64_t y;
} DiophantineResult;

#ifdef __cplusplus
}
#endif

#endif

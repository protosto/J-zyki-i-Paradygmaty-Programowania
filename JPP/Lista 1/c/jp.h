#ifndef JP_H
#define JP_H

#include <stdint.h>
#include "../include/jp_types.h"

#ifdef __cplusplus
extern "C" {
#endif

uint64_t jp_gcd(uint64_t a, uint64_t b);
uint64_t jp_smallest_prime_divisor(uint64_t n);
uint64_t jp_euler_totient(uint64_t n);
DiophantineResult jp_solve_diophantine(uint64_t a, uint64_t b, uint64_t c);

#ifdef __cplusplus
}
#endif

#endif

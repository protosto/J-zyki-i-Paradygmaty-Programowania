#ifndef C_TO_ADA_H
#define C_TO_ADA_H

#include <stdint.h>
#include "../include/jp_types.h"

uint64_t cwrap_ada_gcd(uint64_t a, uint64_t b);
uint64_t cwrap_ada_smallest_prime_divisor(uint64_t n);
uint64_t cwrap_ada_euler_totient(uint64_t n);
DiophantineResult cwrap_ada_solve_diophantine(uint64_t a, uint64_t b, uint64_t c);

#endif

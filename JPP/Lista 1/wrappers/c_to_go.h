#ifndef C_TO_GO_H
#define C_TO_GO_H

#include <stdint.h>
#include "../include/jp_types.h"

uint64_t cwrap_go_gcd(uint64_t a, uint64_t b);
uint64_t cwrap_go_smallest_prime_divisor(uint64_t n);
uint64_t cwrap_go_euler_totient(uint64_t n);
DiophantineResult cwrap_go_solve_diophantine(uint64_t a, uint64_t b, uint64_t c);

#endif

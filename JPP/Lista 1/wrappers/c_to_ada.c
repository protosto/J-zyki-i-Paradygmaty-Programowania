#include "c_to_ada.h"

extern uint64_t ada_gcd(uint64_t a, uint64_t b);
extern uint64_t ada_smallest_prime_divisor(uint64_t n);
extern uint64_t ada_euler_totient(uint64_t n);
extern DiophantineResult ada_solve_diophantine(uint64_t a, uint64_t b, uint64_t c);

uint64_t cwrap_ada_gcd(uint64_t a, uint64_t b) { return ada_gcd(a, b); }
uint64_t cwrap_ada_smallest_prime_divisor(uint64_t n) { return ada_smallest_prime_divisor(n); }
uint64_t cwrap_ada_euler_totient(uint64_t n) { return ada_euler_totient(n); }
DiophantineResult cwrap_ada_solve_diophantine(uint64_t a, uint64_t b, uint64_t c) {
    return ada_solve_diophantine(a, b, c);
}

#include "c_to_go.h"

extern uint64_t go_gcd(uint64_t a, uint64_t b);
extern uint64_t go_smallest_prime_divisor(uint64_t n);
extern uint64_t go_euler_totient(uint64_t n);
extern DiophantineResult go_solve_diophantine(uint64_t a, uint64_t b, uint64_t c);

uint64_t cwrap_go_gcd(uint64_t a, uint64_t b) { return go_gcd(a, b); }
uint64_t cwrap_go_smallest_prime_divisor(uint64_t n) { return go_smallest_prime_divisor(n); }
uint64_t cwrap_go_euler_totient(uint64_t n) { return go_euler_totient(n); }
DiophantineResult cwrap_go_solve_diophantine(uint64_t a, uint64_t b, uint64_t c) {
    return go_solve_diophantine(a, b, c);
}

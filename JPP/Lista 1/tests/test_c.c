#include <stdio.h>
#include <stdint.h>
#include "../c/jp.h"
#include "../wrappers/c_to_ada.h"
#include "../wrappers/c_to_go.h"
#include "test_data.h"

static void print_result(const char *label, DiophantineResult r) {
    if (r.has_solution) {
        printf("%s -> solution: x=%llu, y=%llu\n", label,
               (unsigned long long)r.x, (unsigned long long)r.y);
    } else {
        printf("%s -> no solution in naturals\n", label);
    }
}

int main(void) {
    puts("=== TEST C PROGRAM ===\n");

    for (size_t i = 0; i < sizeof(gcd_cases)/sizeof(gcd_cases[0]); ++i) {
        uint64_t a = gcd_cases[i][0], b = gcd_cases[i][1];
        printf("gcd(%llu,%llu): C=%llu Ada=%llu Go=%llu\n",
               (unsigned long long)a, (unsigned long long)b,
               (unsigned long long)jp_gcd(a,b),
               (unsigned long long)cwrap_ada_gcd(a,b),
               (unsigned long long)cwrap_go_gcd(a,b));
    }
    puts("");

    for (size_t i = 0; i < sizeof(spd_cases)/sizeof(spd_cases[0]); ++i) {
        uint64_t n = spd_cases[i];
        printf("spd(%llu): C=%llu Ada=%llu Go=%llu\n",
               (unsigned long long)n,
               (unsigned long long)jp_smallest_prime_divisor(n),
               (unsigned long long)cwrap_ada_smallest_prime_divisor(n),
               (unsigned long long)cwrap_go_smallest_prime_divisor(n));
    }
    puts("");

    for (size_t i = 0; i < sizeof(phi_cases)/sizeof(phi_cases[0]); ++i) {
        uint64_t n = phi_cases[i];
        printf("phi(%llu): C=%llu Ada=%llu Go=%llu\n",
               (unsigned long long)n,
               (unsigned long long)jp_euler_totient(n),
               (unsigned long long)cwrap_ada_euler_totient(n),
               (unsigned long long)cwrap_go_euler_totient(n));
    }
    puts("");

    for (size_t i = 0; i < sizeof(dio_cases)/sizeof(dio_cases[0]); ++i) {
        EqCase e = dio_cases[i];
        char label[64];
        snprintf(label, sizeof(label), "ax-by=c for a=%llu b=%llu c=%llu",
                 (unsigned long long)e.a, (unsigned long long)e.b, (unsigned long long)e.c);
        print_result(label, jp_solve_diophantine(e.a, e.b, e.c));
        print_result("  Ada", cwrap_ada_solve_diophantine(e.a, e.b, e.c));
        print_result("  Go ", cwrap_go_solve_diophantine(e.a, e.b, e.c));
        puts("");
    }
    return 0;
}

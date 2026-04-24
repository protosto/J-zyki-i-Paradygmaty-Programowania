package main

/*
#cgo CFLAGS: -I../include -I../c
#cgo LDFLAGS: -L../build -ljp_c -ljp_ada
#include <stdint.h>
#include "../include/jp_types.h"
uint64_t jp_gcd(uint64_t a, uint64_t b);
uint64_t jp_smallest_prime_divisor(uint64_t n);
uint64_t jp_euler_totient(uint64_t n);
DiophantineResult jp_solve_diophantine(uint64_t a, uint64_t b, uint64_t c);

uint64_t ada_gcd(uint64_t a, uint64_t b);
uint64_t ada_smallest_prime_divisor(uint64_t n);
uint64_t ada_euler_totient(uint64_t n);
DiophantineResult ada_solve_diophantine(uint64_t a, uint64_t b, uint64_t c);
*/
import "C"
import "fmt"

func main() {
	fmt.Println("=== TEST GO PROGRAM ===")
	fmt.Printf("gcd(48,18): Go=%d C=%d Ada=%d\n",
		gcd(48, 18),
		uint64(C.jp_gcd(48, 18)),
		uint64(C.ada_gcd(48, 18)))

	fmt.Printf("spd(91): Go=%d C=%d Ada=%d\n",
		smallestPrimeDivisor(91),
		uint64(C.jp_smallest_prime_divisor(91)),
		uint64(C.ada_smallest_prime_divisor(91)))

	fmt.Printf("phi(36): Go=%d C=%d Ada=%d\n",
		eulerTotient(36),
		uint64(C.jp_euler_totient(36)),
		uint64(C.ada_euler_totient(36)))

	r1 := solveDiophantine(7, 5, 1)
	r2 := C.jp_solve_diophantine(7, 5, 1)
	r3 := C.ada_solve_diophantine(7, 5, 1)
	fmt.Printf("dio(7,5,1): Go=(%d,%d,%d) C=(%d,%d,%d) Ada=(%d,%d,%d)\n",
		int(r1.has_solution), uint64(r1.x), uint64(r1.y),
		int(r2.has_solution), uint64(r2.x), uint64(r2.y),
		int(r3.has_solution), uint64(r3.x), uint64(r3.y))
}

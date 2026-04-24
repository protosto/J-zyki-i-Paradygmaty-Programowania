package main

/*
#include <stdint.h>
#include "../include/jp_types.h"
*/
import "C"

func gcd(a, b uint64) uint64 {
	for b != 0 {
		a, b = b, a%b
	}
	return a
}

func smallestPrimeDivisor(n uint64) uint64 {
	if n <= 1 {
		return 0
	}
	if n%2 == 0 {
		return 2
	}
	for d := uint64(3); d <= n/d; d += 2 {
		if n%d == 0 {
			return d
		}
	}
	return n
}

func eulerTotient(n uint64) uint64 {
	if n == 0 {
		return 0
	}
	result := n
	temp := n
	if temp%2 == 0 {
		result -= result / 2
		for temp%2 == 0 {
			temp /= 2
		}
	}
	for p := uint64(3); p <= temp/p; p += 2 {
		if temp%p == 0 {
			result -= result / p
			for temp%p == 0 {
				temp /= p
			}
		}
	}
	if temp > 1 {
		result -= result / temp
	}
	return result
}

func egcd(a, b int64) (int64, int64, int64) {
	if b == 0 {
		return a, 1, 0
	}
	g, x1, y1 := egcd(b, a%b)
	return g, y1, x1-(a/b)*y1
}

func ceilDiv(a, b int64) int64 {
	q := a / b
	r := a % b
	if r != 0 && ((r > 0) == (b > 0)) {
		q++
	}
	return q
}

func floorDiv(a, b int64) int64 {
	q := a / b
	r := a % b
	if r != 0 && ((r > 0) != (b > 0)) {
		q--
	}
	return q
}

func solveDiophantine(a, b, c uint64) C.DiophantineResult {
	res := C.DiophantineResult{has_solution: 0, x: 0, y: 0}
	if a == 0 && b == 0 {
		if c == 0 {
			res.has_solution = 1
		}
		return res
	}
	if a == 0 {
		return res
	}
	if b == 0 {
		if c%a == 0 {
			res.has_solution = 1
			res.x = C.uint64_t(c / a)
			res.y = 0
		}
		return res
	}

	aa, bb, cc := int64(a), int64(b), int64(c)
	g, x0, y0 := egcd(aa, bb)
	if g < 0 {
		g, x0, y0 = -g, -x0, -y0
	}
	if cc%g != 0 {
		return res
	}

	x := x0 * (cc / g)
	y := -y0 * (cc / g)
	stepX := bb / g
	stepY := aa / g
	kMin := ceilDiv(-x, stepX)
	kMax := floorDiv(y, stepY)
	if kMin > kMax {
		return res
	}
	k := kMin
	x += stepX * k
	y -= stepY * k
	if x < 0 || y < 0 {
		return res
	}
	res.has_solution = 1
	res.x = C.uint64_t(x)
	res.y = C.uint64_t(y)
	return res
}

//export go_gcd
func go_gcd(a, b C.uint64_t) C.uint64_t {
	return C.uint64_t(gcd(uint64(a), uint64(b)))
}

//export go_smallest_prime_divisor
func go_smallest_prime_divisor(n C.uint64_t) C.uint64_t {
	return C.uint64_t(smallestPrimeDivisor(uint64(n)))
}

//export go_euler_totient
func go_euler_totient(n C.uint64_t) C.uint64_t {
	return C.uint64_t(eulerTotient(uint64(n)))
}

//export go_solve_diophantine
func go_solve_diophantine(a, b, c C.uint64_t) C.DiophantineResult {
	return solveDiophantine(uint64(a), uint64(b), uint64(c))
}

func main() {}

#include "jp.h"
#include <limits.h>

static int64_t egcd_int64(int64_t a, int64_t b, int64_t *x, int64_t *y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    int64_t x1 = 0, y1 = 0;
    int64_t g = egcd_int64(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

static int64_t ceil_div_int64(int64_t a, int64_t b) {
    int64_t q = a / b;
    int64_t r = a % b;
    if (r != 0 && ((r > 0) == (b > 0))) {
        q++;
    }
    return q;
}

static int64_t floor_div_int64(int64_t a, int64_t b) {
    int64_t q = a / b;
    int64_t r = a % b;
    if (r != 0 && ((r > 0) != (b > 0))) {
        q--;
    }
    return q;
}

uint64_t jp_gcd(uint64_t a, uint64_t b) {
    while (b != 0) {
        uint64_t t = b;
        b = a % b;
        a = t;
    }
    return a;
}

uint64_t jp_smallest_prime_divisor(uint64_t n) {
    if (n <= 1) {
        return 0;
    }
    if ((n % 2ULL) == 0ULL) {
        return 2;
    }
    for (uint64_t d = 3; d <= n / d; d += 2) {
        if (n % d == 0) {
            return d;
        }
    }
    return n;
}

uint64_t jp_euler_totient(uint64_t n) {
    if (n == 0) {
        return 0;
    }
    uint64_t result = n;
    uint64_t temp = n;

    if (temp % 2ULL == 0ULL) {
        result -= result / 2ULL;
        while (temp % 2ULL == 0ULL) {
            temp /= 2ULL;
        }
    }

    for (uint64_t p = 3; p <= temp / p; p += 2) {
        if (temp % p == 0) {
            result -= result / p;
            while (temp % p == 0) {
                temp /= p;
            }
        }
    }

    if (temp > 1) {
        result -= result / temp;
    }

    return result;
}

DiophantineResult jp_solve_diophantine(uint64_t a, uint64_t b, uint64_t c) {
    DiophantineResult res = {0, 0, 0};

    if (a == 0 && b == 0) {
        if (c == 0) {
            res.has_solution = 1;
        }
        return res;
    }

    if (a == 0) {
        if (c == 0) {
            res.has_solution = 1;
            res.x = 0;
            res.y = 0;
            return res;
        }
        if (b != 0 && c % b == 0) {
            return res;
        }
        return res;
    }

    if (b == 0) {
        if (c % a == 0) {
            res.has_solution = 1;
            res.x = c / a;
            res.y = 0;
        }
        return res;
    }

    if (a > (uint64_t)INT64_MAX || b > (uint64_t)INT64_MAX || c > (uint64_t)INT64_MAX) {
        return res;
    }

    int64_t aa = (int64_t)a;
    int64_t bb = (int64_t)b;
    int64_t cc = (int64_t)c;

    int64_t x0 = 0, y0 = 0;
    int64_t g = egcd_int64(aa, bb, &x0, &y0);
    if (g < 0) {
        g = -g;
        x0 = -x0;
        y0 = -y0;
    }

    if (cc % g != 0) {
        return res;
    }

    int64_t scale = cc / g;
    int64_t x = x0 * scale;
    int64_t y = -(y0 * scale);

    int64_t step_x = bb / g;
    int64_t step_y = aa / g;

    int64_t k_min = ceil_div_int64((int64_t)(-x), step_x);
    int64_t k_max = floor_div_int64((int64_t)y, step_y);

    if (k_min > k_max) {
        return res;
    }

    int64_t k = k_min;
    x += step_x * k;
    y -= step_y * k;

    if (x < 0 || y < 0) {
        return res;
    }

    res.has_solution = 1;
    res.x = (uint64_t)x;
    res.y = (uint64_t)y;
    return res;
}

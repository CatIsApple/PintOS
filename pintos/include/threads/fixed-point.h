#ifndef THREADS_FIXED_POINT_H
#define THREADS_FIXED_POINT_H

#include <stdint.h>

/* Signed 17.14 fixed point. Use 64 bits for intermediate products. */
typedef int32_t fixed_t;
#define FP_ONE (1 << 14)

static inline fixed_t
fp_from_int (int n) {
	return n * FP_ONE;
}

static inline int
fp_to_int (fixed_t value) {
	return value / FP_ONE;
}

static inline fixed_t
fp_mul (fixed_t x, fixed_t y) {
	return (int64_t) x * y / FP_ONE;
}

static inline fixed_t
fp_div (fixed_t x, fixed_t y) {
	return (int64_t) x * FP_ONE / y;
}

/* Round the scaled value once, including negative recent_cpu values. */
static inline int
fp_hundredths (fixed_t value) {
	int64_t scaled = (int64_t) value * 100;
	return (scaled + (scaled < 0 ? -FP_ONE / 2 : FP_ONE / 2)) / FP_ONE;
}

#endif /* threads/fixed-point.h */


#ifndef WRAPPER_H
#define WRAPPER_H

#include <stdint.h>
#include <stddef.h>

// Parallel computations via Rayon
int32_t parallel_square_sum(const int32_t *ptr, size_t len);
void parallel_prefix_sum(const int32_t *ptr, int32_t *out_ptr, size_t len);
int32_t parallel_max(const int32_t *ptr, size_t len);

#endif

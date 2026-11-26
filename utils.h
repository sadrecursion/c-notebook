#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stddef.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

bool is_power_of_two(size_t n) {
    return n != 0 && (n & (n - 1)) == 0;
}

// Aligns a number up to the next multiple of `align`.
// `align` must be greater than zero and a power of two.
size_t align_up(size_t pos, size_t align) {
    if (pos > SIZE_MAX - (align - 1)) {
        fprintf(stderr, "align_up: overflow (pos=%zu, align=%zu)\n", pos, align);
        abort();
    }

    return (pos + align - 1) & ~(align - 1);
}

#endif

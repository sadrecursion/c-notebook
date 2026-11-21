#ifndef ALIGN_H
#define ALIGN_H

#include <stdckdint.h>
#include <stddef.h>

enum AlignResult {
    ALIGN_OK = 0,
    ALIGN_ERR_INVALID,
    ALIGN_ERR_OVERFLOW,
};

/// Aligns a number up to the next multiple of `align`.
///
/// `align` must be greater than zero and a power of two.
/// `result` points to where the aligned result is stored.
/// Its value remains unchanged on error.
///
/// Returns an `AlignResult`.
enum AlignResult
align_up(size_t* result, size_t pos, size_t align) {
    // Check if align is zero or a power of two.
    if (align == 0 || (align & (align - 1)) != 0) {
        return ALIGN_ERR_INVALID;
    }

    size_t tmp;

    if (ckd_add(&tmp, pos, align - 1)) {
        return ALIGN_ERR_OVERFLOW;
    }

    *result = tmp & ~(align - 1);
    return ALIGN_OK;
}

#endif

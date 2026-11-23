#ifndef VIRTUAL_MEMORY_ARENA_H
#define VIRTUAL_MEMORY_ARENA_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdckdint.h>
#include <sys/mman.h>
#include <stddef.h>

#include "macros.h"
#include "align.h"

struct Arena {
    unsigned char* base;

    size_t capacity;
    size_t commit_size;
    size_t committed;
    size_t pos;
};

// Reserves PROT_NONE virtual memory.
//
// `capacity` is the memory size to reserve in bytes.
//
// Returns a pointer to the reserved memory on success or NULL on failure.
void*
reserve_memory(size_t capacity) {
    void* result = mmap(0, capacity, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS,
                        -1, 0);

    if (result == MAP_FAILED) {
        return NULL;
    }

    return result;
}

// Initializes an `Arena`.
//
// `arena` points to the arena to initialize.
// `capacity` is the amount of memory to reserve, in bytes.
// `commit_size` is the amount of memory to commit at a time, in bytes.
//
// Returns `true` on success or `false` on error.
bool
init_arena(struct Arena* arena, size_t capacity, size_t commit_size) {
    *arena = (struct Arena){0};

    void* base = reserve_memory(capacity);
    if (base == NULL) {
        perror("reserve_memory");
        return false;
    }

    arena->base = base;
    arena->capacity = capacity;
    arena->commit_size = commit_size;
    arena->committed = 0;
    arena->pos = 0;

    return true;
}

// Deletes an initialized arena.
//
// Returns `0` on success, or `-1` on failure.
int
delete_arena(struct Arena* arena) {
    return munmap(arena->base, arena->capacity);
}

// Reserves memory in the arena, committing additional memory as needed to
// accommodate the requested size. If a commit fails, the arena remains in a
// consistent state, updated up to the point immediately preceding the
// failure.
//
// `arena` points to the arena.
// `size` is the amount of bytes to reserve.
// `align` is the required alignment boundary.
//
// Returns a pointer to the reserved memory, or `NULL` on error.
void*
arena_push(struct Arena* arena, size_t size, size_t align) {
    size_t aligned;

    if (align_up(&aligned, arena->pos, align) != ALIGN_OK) {
        return NULL;
    }

    size_t new_pos;

    if (ckd_add(&new_pos, aligned, size)) {
        return NULL;
    }

    if (new_pos > arena->capacity) {
        return NULL;
    }

    if (new_pos > arena->committed) {
        size_t new_committed = arena->committed;

        while (new_committed < new_pos) {
            if (ckd_add(&new_committed, new_committed, arena->commit_size)) {
                return NULL;
            }

            if (new_committed > arena->capacity) {
                return NULL;
            }

            int result = mprotect(arena->base + arena->committed, arena->commit_size, PROT_READ | PROT_WRITE);
            if (result == -1) {
                perror("arena_push");
                return NULL;
            }

            arena->committed = new_committed;
        }
    }

    arena->pos = new_pos;
    return arena->base + new_pos;
}

// Restores the arena's position.
//
// `arena` points to the arena.
// `size` is the number of bytes to reclaim.
bool
arena_pop(struct Arena* arena, size_t size) {
    if (size > arena->pos) {
        return false;
    }

    arena->pos -= size;
    return true;
}

#endif

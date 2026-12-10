#ifndef ARR_H
#define ARR_H

/* Stretchy array: macros only, header only. Needs C11 (_Generic).
 *
 *   int *a = NULL;            // an empty array is just a NULL pointer
 *   arr_push(a, 42);
 *   arr_push(pts, (Point){1, 2});   // compound literals work
 *   printf("%zu\n", arr_len(a));
 *   arr_free(a);
 *
 * Rules:
 *  - push/resize/reserve/init may move the array, so `arr` must be an lvalue
 *    (a variable or *ptr), never a function call result. A helper that
 *    pushes takes `int **out` and pushes onto `*out`.
 *  - Do not put side effects (a++, f()) in the `arr` argument.
 *  - Statement macros (push, pop, init, ...) cannot be used as expressions.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

typedef struct {
    size_t count;
    size_t capacity;
} ArrHeader;   /* 16 bytes on 64-bit, so the data stays 16-byte aligned */

#define ARR_INIT_CAPACITY 64

/* ---- queries (expressions, NULL-safe) ---- */
#define ARR_HDR(arr)  ((ArrHeader *)(arr) - 1)
#define arr_len(arr)  ((arr) ? ARR_HDR(arr)->count : (size_t)0)
#define arr_cap(arr)  ((arr) ? ARR_HDR(arr)->capacity : (size_t)0)
#define arr_last(arr) (assert(arr_len(arr) > 0), (arr)[arr_len(arr) - 1])

/* ---- memory ---- */

/* Make room for at least n elements. Does not change the length. */
#define arr_reserve(arr, n)                                                         \
    do {                                                                            \
        size_t need_ = (n);                                                         \
        if (need_ > arr_cap(arr)) {                                                 \
            size_t cap_ = arr_cap(arr) ? arr_cap(arr) : ARR_INIT_CAPACITY;          \
            ArrHeader *old_ = (arr) ? ARR_HDR(arr) : NULL;                          \
            ArrHeader *h_;                                                          \
            while (cap_ < need_) cap_ *= 2;                                         \
            h_ = realloc(old_, sizeof(ArrHeader) + cap_ * sizeof(*(arr)));          \
            if (!h_) { perror("arr_reserve: realloc"); exit(EXIT_FAILURE); }        \
            if (!old_) h_->count = 0;                                               \
            h_->capacity = cap_;                                                    \
            (arr) = (void *)(h_ + 1);                                               \
        }                                                                           \
    } while (0)

/* Set the length to n. New slots are zero-filled. */
#define arr_resize(arr, n)                                                          \
    do {                                                                            \
        size_t n_ = (n);                                                            \
        size_t old_len_ = arr_len(arr);                                             \
        arr_reserve(arr, n_);                                                       \
        if (n_ > old_len_)                                                          \
            memset((arr) + old_len_, 0, (n_ - old_len_) * sizeof(*(arr)));          \
        if (arr) ARR_HDR(arr)->count = n_;                                          \
    } while (0)

/* Start a fresh array of len zeroed elements. `arr` must be NULL/uninitialised
 * (it is overwritten, not freed). Equivalent to `arr = NULL; arr_resize(...)`. */
#define arr_init(arr, len)                                                          \
    do {                                                                            \
        (arr) = NULL;                                                               \
        arr_resize(arr, len);                                                       \
    } while (0)

#define arr_clear(arr) do { if (arr) ARR_HDR(arr)->count = 0; } while (0)

#define arr_free(arr)                                                               \
    do { if (arr) free(ARR_HDR(arr)); (arr) = NULL; } while (0)

#define const_arr_free(arr)                                                          \
    do { if (arr) free(ARR_HDR(arr)); } while (0)

/* ---- mutation ---- */
#define arr_push(arr, ...)                                                          \
    do {                                                                            \
        arr_reserve(arr, arr_len(arr) + 1);                                         \
        (arr)[ARR_HDR(arr)->count++] = (__VA_ARGS__);                               \
    } while (0)

/* Remove the last element and store it in out. */
#define arr_pop(arr, out)                                                           \
    do {                                                                            \
        assert(arr_len(arr) > 0);                                                   \
        (out) = (arr)[--ARR_HDR(arr)->count];                                       \
    } while (0)

/* ---- algorithms ---- */
#define arr_max(arr, out)                                                           \
    do {                                                                            \
        size_t i_;                                                                  \
        assert(arr_len(arr) > 0);                                                   \
        (out) = (arr)[0];                                                           \
        for (i_ = 1; i_ < arr_len(arr); i_++)                                       \
            if ((arr)[i_] > (out)) (out) = (arr)[i_];                               \
    } while (0)

#define arr_min(arr, out)                                                           \
    do {                                                                            \
        size_t i_;                                                                  \
        assert(arr_len(arr) > 0);                                                   \
        (out) = (arr)[0];                                                           \
        for (i_ = 1; i_ < arr_len(arr); i_++)                                       \
            if ((arr)[i_] < (out)) (out) = (arr)[i_];                               \
    } while (0)

/* out = index of the first element equal to val, or -1. `out` must be signed
 * (ptrdiff_t / int64_t). */
#define arr_search(arr, val, out)                                                   \
    do {                                                                            \
        size_t i_;                                                                  \
        (out) = -1;                                                                 \
        for (i_ = 0; i_ < arr_len(arr); i_++) {                                     \
            if ((arr)[i_] == (val)) { (out) = (ptrdiff_t)i_; break; }               \
        }                                                                           \
    } while (0)

/* Picks the printf format from the element type. Unsupported element types
 * (structs, pointers) fail to compile. List underlying types, not
 * int64_t/size_t, which are aliases and would give duplicate-case errors. */
#define ARR_FMT(x) _Generic((x),                                                    \
    char: "%c", signed char: "%d", unsigned char: "%u",                             \
    short: "%d", unsigned short: "%u",                                              \
    int: "%d", unsigned int: "%u",                                                  \
    long: "%ld", unsigned long: "%lu",                                              \
    long long: "%lld", unsigned long long: "%llu",                                  \
    float: "%g", double: "%g", _Bool: "%d")

#define arr_print(arr)                                                              \
    do {                                                                            \
        size_t i_;                                                                  \
        printf("[");                                                                \
        for (i_ = 0; i_ < arr_len(arr); i_++) {                                     \
            if (i_) printf(", ");                                                   \
            printf(ARR_FMT((arr)[0]), (arr)[i_]);                                   \
        }                                                                           \
        printf("]\n");                                                              \
    } while (0)

#endif /* ARR_H */
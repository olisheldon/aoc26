#ifndef STO_H_
#define STO_H_

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#define NOB_IMPLEMENTATION
#include "nob.h"

typedef struct {
    size_t count;
    size_t capacity;
} ArrHeader;

#define ARR_INIT_CAPACITY 256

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

#define arr_fill(arr, val)                                                          \
    do {                                                                            \
        for (size_t i = 0; i < arr_len(arr); ++i)                                   \
        {                                                                           \
            arr[i] = val;                                                           \
        }                                                                           \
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

// SET STUFF
typedef enum {
    SLOT_EMPTY = 0,  // zero, so calloc gives us empty slots
    SLOT_USED,
    SLOT_TOMB,
} SlotState;

typedef struct {
    Nob_String_View key;
    SlotState state;
} SetSlot;

typedef struct {
    SetSlot *slots;
    size_t count;     // live keys
    size_t tombs;     // tombstones
    size_t capacity;  // power of two, or 0
} Set;

static uint64_t sv_hash(Nob_String_View sv);

// Returns the slot holding sv, or NULL if it isn't present.
// Steps over tombstones, stops only at an empty slot.
static SetSlot *nob_sv_set_lookup(SetSlot *slots, size_t cap, Nob_String_View sv);

// Returns the slot holding sv if present; otherwise the best place to insert it:
// the first tombstone on the probe path, or the empty slot that ended the search.
// Requires cap > 0.
static SetSlot *nob_sv_set_insert_slot(SetSlot *slots, size_t cap, Nob_String_View sv);

// Rebuild into a table of new_cap slots. Only live keys are copied, so tombstones vanish.
static void nob_sv_set_rehash(Set *s, size_t new_cap);

// Returns true if newly added, false if already present.
bool nob_sv_set_add(Set *s, Nob_String_View sv);

bool nob_sv_set_contains(Set *s, Nob_String_View sv);

// Returns true if removed, false if it was not present.
bool nob_sv_set_remove(Set *s, Nob_String_View sv);

void nob_sv_set_free(Set *s);


#endif // STO_H_

#ifdef STO_IMPLEMENTATION



static uint64_t sv_hash(Nob_String_View sv) {
    uint64_t h = 14695981039346656037ull;
    for (size_t i = 0; i < sv.count; i++) {
        h ^= (unsigned char)sv.data[i];
        h *= 1099511628211ull;
    }
    return h;
}

// Returns the slot holding sv, or NULL if it isn't present.
// Steps over tombstones, stops only at an empty slot.
static SetSlot *nob_sv_set_lookup(SetSlot *slots, size_t cap, Nob_String_View sv) {
    if (cap == 0) return NULL;
    size_t i = sv_hash(sv) & (cap - 1);
    while (slots[i].state != SLOT_EMPTY) {
        if (slots[i].state == SLOT_USED && nob_sv_eq(slots[i].key, sv)) {
            return &slots[i];
        }
        i = (i + 1) & (cap - 1);
    }
    return NULL;
}

// Returns the slot holding sv if present; otherwise the best place to insert it:
// the first tombstone on the probe path, or the empty slot that ended the search.
// Requires cap > 0.
static SetSlot *nob_sv_set_insert_slot(SetSlot *slots, size_t cap, Nob_String_View sv) {
    size_t i = sv_hash(sv) & (cap - 1);
    SetSlot *first_tomb = NULL;
    while (slots[i].state != SLOT_EMPTY) {
        if (slots[i].state == SLOT_USED && nob_sv_eq(slots[i].key, sv)) {
            return &slots[i];
        }
        if (slots[i].state == SLOT_TOMB && !first_tomb) {
            first_tomb = &slots[i];
        }
        i = (i + 1) & (cap - 1);
    }
    return first_tomb ? first_tomb : &slots[i];
}

// Rebuild into a table of new_cap slots. Only live keys are copied, so tombstones vanish.
static void nob_sv_set_rehash(Set *s, size_t new_cap) {
    SetSlot *new_slots = calloc(new_cap, sizeof *new_slots);
    for (size_t i = 0; i < s->capacity; i++) {
        if (s->slots[i].state == SLOT_USED) {
            *nob_sv_set_insert_slot(new_slots, new_cap, s->slots[i].key) = s->slots[i];
        }
    }
    free(s->slots);
    s->slots = new_slots;
    s->capacity = new_cap;
    s->tombs = 0;
}

// Returns true if newly added, false if already present.
bool nob_sv_set_add(Set *s, Nob_String_View sv) {
    // Tombstones count towards the load factor: probing treats them as occupied,
    // and we need at least one truly empty slot for lookups to terminate.
    if ((s->count + s->tombs + 1) * 2 > s->capacity) {
        size_t new_cap = s->capacity ? s->capacity : 16;
        // Only double if live keys need it; otherwise rehash in place to purge tombstones.
        if ((s->count + 1) * 2 > new_cap) new_cap *= 2;
        nob_sv_set_rehash(s, new_cap);
    }

    SetSlot *slot = nob_sv_set_insert_slot(s->slots, s->capacity, sv);
    if (slot->state == SLOT_USED) return false;
    if (slot->state == SLOT_TOMB) s->tombs--;  // reusing a tombstone
    slot->key = sv;
    slot->state = SLOT_USED;
    s->count++;
    return true;
}

bool nob_sv_set_contains(Set *s, Nob_String_View sv) {
    return nob_sv_set_lookup(s->slots, s->capacity, sv) != NULL;
}

// Returns true if removed, false if it was not present.
bool nob_sv_set_remove(Set *s, Nob_String_View sv) {
    SetSlot *slot = nob_sv_set_lookup(s->slots, s->capacity, sv);
    if (!slot) return false;
    slot->key = (Nob_String_View){0};
    slot->state = SLOT_TOMB;
    s->count--;
    s->tombs++;
    return true;
}

void nob_sv_set_free(Set *s) {
    free(s->slots);
    *s = (Set){0};
}

#endif // NOB_IMPLEMENTATION

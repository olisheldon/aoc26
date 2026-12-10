#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <stdint.h>
#include <string.h>

#define MAX_KEY_VALUE 999


void check(bool condition, const char* func, int line)
{
    if (condition)
        return;
    perror(func);
    fprintf(stderr, "%s failed in file %s at line # %d\n", func, __FILE__, line - 1);
    exit(EXIT_FAILURE);
}

size_t parseCounter(const char *s, int64_t arr[MAX_KEY_VALUE])
{
    size_t numsCount = 0;
    if (!arr) return 0;

    const char *p = s;
    for (;;) {
        char *end;
        errno = 0;
        int64_t v = strtoll(p, &end, 10);
        if (end == p)                 /* no more numbers */
            break;
        if (errno == ERANGE || v < INT64_MIN || v > INT64_MAX) {
            fprintf(stderr, "value out of int range\n");
            return 0;
        }
        arr[(int64_t)v] += 1;
        numsCount += 1;
        p = end;
    }
    return numsCount;
}

typedef struct
{
    int64_t value;
    int64_t count;
} Entry;

static int cmp_count_desc(const void *a, const void *b)
{
    const Entry *x = a;
    const Entry *y = b;

    // Avoid `y->count - x->count`: it can overflow or wrap for unsigned types.
    if (x->count < y->count) return 1;
    if (x->count > y->count) return -1;
    return 0;
}

int main()
{
    char* buffer = 0;
    long length;
    FILE* file = fopen("../../data/day1.txt", "r");
    fseek(file, 0, SEEK_END);
    length = ftell (file);
    fseek(file, 0, SEEK_SET);
    buffer = malloc(length);
    fread(buffer, 1, length, file);
    fclose(file);
    int64_t arr[MAX_KEY_VALUE] = {0};
    size_t numsCount = parseCounter(buffer, arr);
    free(buffer);
    if (!numsCount) return 1;

    Entry freqs[MAX_KEY_VALUE];
    for (size_t i = 0; i < MAX_KEY_VALUE; ++i)
    {
        freqs[i] = (Entry){
            .value = i,
            .count = arr[i],
        };
    }
    qsort(freqs, MAX_KEY_VALUE, sizeof freqs[0], cmp_count_desc);
    printf("part1: %lu\n", freqs[0].value * freqs[1].value * freqs[2].value);

    int64_t res = 1;
    size_t count = 0;
    for (size_t i = MAX_KEY_VALUE; i-- > 0 && count < 3; )
    {
        if (freqs[i].count > 0)
        {
            res *= freqs[i].value;
            ++count;
        }
    }
    printf("part2: %lu\n", res);
    return 0;
}
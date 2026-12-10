#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <errno.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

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

int main()
{
    char* buffer = 0;
    long length;
    FILE* file = fopen("../../data/day1.txt", "r");
    check(file != NULL, "fopen()", __LINE__);
    int seek = fseek(file, 0, SEEK_END);
    check(seek == 0, "fseek()", __LINE__);
    length = ftell (file);
    seek = fseek(file, 0, SEEK_SET);
    check(seek == 0, "fseek()", __LINE__);
    buffer = malloc(length);
    check(buffer != NULL, "malloc()", __LINE__);
    size_t fr = fread(buffer, 1, length, file);
    check(fr != 0, "fread()", __LINE__);
    // fwrite(buffer, 1, fr, stdout);

    fclose(file);

    int64_t arr[MAX_KEY_VALUE];
    size_t numsCount = parseCounter(buffer, arr);
    free(buffer);
    printf("numsCount: %lu\n", numsCount);
    if (!numsCount) return 1;


    return 0;
}
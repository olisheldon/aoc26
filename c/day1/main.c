#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <errno.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
#include "arr.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))


void check(bool condition, const char* func, int line)
{
    if (condition)
        return;
    perror(func);
    fprintf(stderr, "%s failed in file %s at line # %d\n", func, __FILE__, line - 1);
    exit(EXIT_FAILURE);
}

int64_t *parse_int32s(const char *s, size_t *numsCount)
{
    size_t cap = 64, n = 0;
    int64_t *arr = malloc(cap * sizeof *arr);
    if (!arr) return NULL;

    const char *p = s;
    for (;;) {
        char *end;
        errno = 0;
        long v = strtol(p, &end, 10);
        if (end == p)                 /* no more numbers */
            break;
        if (errno == ERANGE || v < INT32_MIN || v > INT32_MAX) {
            fprintf(stderr, "value out of int32 range\n");
            free(arr);
            return NULL;
        }
        if (n == cap) {               /* grow the array */
            cap *= 2;
            int64_t *tmp = realloc(arr, cap * sizeof *arr);
            if (!tmp) { free(arr); return NULL; }
            arr = tmp;
        }
        arr[n++] = (int64_t)v;
        p = end;
    }
    *numsCount = n;
    return arr;
}

typedef struct
{
    int64_t value;
    int64_t value;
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

    size_t numsCount = 0;
    int64_t *nums = parse_int32s(buffer, &numsCount);
    free(buffer);
    if (!nums) return 1;

    int64_t maxNum = 0;
    for (size_t i = 0; i < numsCount; ++i)
    {
        maxNum = MAX(maxNum, nums[i]);
    }

    int64_t *numToFreq = NULL; // num to frequency
    arr_init(numToFreq, maxNum + 1);
    for (size_t i = 0; i < numsCount; i++)
    {
        numToFreq[nums[i]]++;
    }
    for (size_t i = 0; i < arr_len(numToFreq); i++)
    {
        printf("%li: %lu\n", i, numToFreq[i]);
    }

    // how do we know how many to choose?
    // we need a data structure frequency to arr(nums)
    int64_t **freqs = NULL;
    int maxFreq = 0;
    arr_max(numToFreq, maxFreq);
    arr_init(freqs, maxFreq);
    // for (size_t i = 0; i < maxNum + 1; i++)
    // {

    // }

    // take the top 3
    // int resCount = 0;
    int64_t res = 1;
    // for (size_t num = maxNum; num >= 0; --num)
    // {
    //     if (0 != numToFreq[num])
    //     {
    //         printf("%li, %lu, %lu\n", num, numToFreq[num], res);
    //         res *= num;
    //         resCount++;
    //         if (3 == resCount)
    //         {
    //             break;
    //         }
    //     }
    // }

    // rely on the fact that there should be no ambiguity in choice, so top 3 are either 1,1,1 1,2 2,1 3
    printf("part1: %lu\n", res);
    free(nums);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <errno.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    size_t numsCount;
    size_t capacity;
} Header;

#define ARR_INIT_CAPACITY 64

#define arr_init(arr, len) \
    size_t init_capacity = MAX(len, ARR_INIT_CAPACITY); \
    Header *header = malloc(sizeof(*arr)*init_capacity + sizeof(Header));   \
    header->numsCount = len;                                                        \
    header->capacity = init_capacity;                             \
    arr = (void*)(header + 1); \
    memset(arr, 0, len);
    

#define arr_push(arr, x)                                                              \
    do {                                                                              \
        if (arr == NULL) {                                                            \
            Header *header = malloc(sizeof(*arr)*ARR_INIT_CAPACITY + sizeof(Header)); \
            header->numsCount = 0;                                                        \
            header->capacity = ARR_INIT_CAPACITY;                                     \
            arr = (void*)(header + 1);                                                \
        }                                                                             \
        Header *header = (Header*)(arr) - 1;                                          \
        if (header->numsCount >= header->capacity) {                                     \
            header->capacity *= 2; \
            header = realloc(header, sizeof(*arr)*header->capacity + sizeof(Header)); \
            arr = (void*)(header + 1);                                                \
        } \
        (arr)[header->numsCount++] = (x);                                                 \
    } while(0)

#define arr_len(arr) ((Header*)(arr) - 1)->numsCount

#define arr_free(arr) free((Header*)(arr) - 1)

void check(bool condition, const char* func, int line)
{
    if (condition)
        return;
    perror(func);
    fprintf(stderr, "%s failed in file %s at line # %d\n", func, __FILE__, line - 1);
    exit(EXIT_FAILURE);
}

int32_t *parse_int32s(const char *s, size_t *numsCount)
{
    size_t cap = 64, n = 0;
    int32_t *arr = malloc(cap * sizeof *arr);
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
            int32_t *tmp = realloc(arr, cap * sizeof *arr);
            if (!tmp) { free(arr); return NULL; }
            arr = tmp;
        }
        arr[n++] = (int32_t)v;
        p = end;
    }
    *numsCount = n;
    return arr;
}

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
    int32_t *nums = parse_int32s(buffer, &numsCount);
    free(buffer);
    if (!nums) return 1;

    uint32_t maxNum = 0;
    for (size_t i = 0; i < numsCount; ++i)
    {
        maxNum = MAX(maxNum, nums[i]);
    }

    uint32_t *bins = NULL;
    arr_init(bins, maxNum + 1);
    for (size_t i = 0; i < numsCount; i++)
    {
        bins[nums[i]]++;
    }
    for (size_t i = 0; i < maxNum; i++)
    {
        printf("%li: %u\n", i, bins[i]);
    }

    // // take the top 3
    // int resCount = 0;
    // uint32_t res = 1;
    // for (size_t num = maxNum; num >= 0; --num)
    // {
    //     if (0 != bins[num])
    //     {
    //         printf("%li, %u, %u\n", num, bins[num], res);
    //         res *= num;
    //         resCount++;
    //         if (3 == resCount)
    //         {
    //             break;
    //         }
    //     }
    // }

    
    printf("part1: %u\n", res);
    free(nums);

    return 0;
}
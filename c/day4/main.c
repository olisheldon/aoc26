#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sto.h"
#define NOB_IMPLEMENTATION
#include "nob.h"

const char COLORS[] = "roygbv";
const char INPUT_FILE[] = "../../data/day4.txt";
#define SENTINEL 'X'

bool isContradiction(const size_t instructionLen, Nob_String_View barcode)
{
    char* res = NULL;
    arr_resize(res, instructionLen);
    arr_fill(res, SENTINEL);
    

    for (size_t i = 0; i < barcode.count; ++i)
    {
        if (barcode.data[i] == '?') continue;
        if (
            res[i % instructionLen] != SENTINEL && 
            res[i % instructionLen] != barcode.data[i]
        )
        {
            return true;
        }
        res[i % instructionLen] = barcode.data[i];
    }

    return false;
}

uint64_t optimize(const Nob_String_View* barcodes)
{
    uint64_t res = 0;
    for (size_t i = 0; i < arr_len(barcodes); ++i)
    {
        for (size_t instructionLen = 1; instructionLen <= barcodes[i].count; ++instructionLen)
        {
            if (!isContradiction(instructionLen, barcodes[i]))
            {
                res += instructionLen;
                break;
            }
        }
    }
    return res;
}

int main()
{
    Nob_String_Builder sb = {0};
    if (!nob_read_entire_file(INPUT_FILE, &sb)) return 0;

    Nob_String_View* barcodes = NULL;
    size_t i = 0;
    while (i < sb.count)
    {
        size_t j = i;
        for (; j < sb.count && (sb.items[j] != '\n'); ++j) {}

        arr_push(barcodes, (Nob_String_View){
            .count = j - i,
            .data = sb.items + i
        });

        i = j + 1;
    }

    printf("part1: %zu\n", optimize(barcodes));

    
    char* concat = NULL;
    for (size_t i = 0; i < arr_len(barcodes); ++i)
    {
        for (size_t j = 0; j < barcodes[i].count; ++j)
        {
            arr_push(concat, barcodes[i].data[j]);
        }
    }
    Nob_String_View* concatBarcodes = NULL;
    arr_push(concatBarcodes, (Nob_String_View)
    {
        .count = arr_len(concat),
        .data = concat,
    });
    printf("part2: %zu\n", optimize(concatBarcodes));




    
    return 0;
}

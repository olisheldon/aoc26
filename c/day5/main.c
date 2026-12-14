#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sto.h"
#define NOB_IMPLEMENTATION
#include "nob.h"

const char INPUT_FILE[] = "../../data/day5.txt";
typedef enum {
    BUTTON_APPEND,
    BUTTON_MULT,
    BUTTON_DIV,
    BUTTON_REPLACE,
    BUTTON_OCT,
    BUTTON_BKSP
} ButtonType;

ButtonType parseButtonType(const Nob_String_View button)
{
    if (nob_sv_contains(button, nob_sv_from_cstr("*"))) return BUTTON_MULT;
    else if (nob_sv_contains(button, nob_sv_from_cstr("/"))) return BUTTON_DIV;
    else if (nob_sv_contains(button, nob_sv_from_cstr("->"))) return BUTTON_REPLACE;
    else if (nob_sv_contains(button, nob_sv_from_cstr("oct"))) return BUTTON_OCT;
    else if (nob_sv_contains(button, nob_sv_from_cstr("bksp"))) return BUTTON_BKSP;
    else return BUTTON_APPEND;
}

int main()
{
    Nob_String_Builder sb = {0};
    if (!nob_read_entire_file(INPUT_FILE, &sb)) return 0;

    Nob_String_View* buttons = NULL;
    size_t i = 0;
    while (i < sb.count)
    {
        size_t j = i;
        for (; j < sb.count && (sb.items[j] != ' '); ++j) {}

        arr_push(buttons, (Nob_String_View){
            .count = j - i,
            .data = sb.items + i
        });

        i = j + 1;
    }

    printf("part1: %zu\n", optimize(buttons));




    
    return 0;
}

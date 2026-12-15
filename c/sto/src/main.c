#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "nob.h"
#define STO_IMPLEMENTATION
#include "sto.h"

#define num1 "num1"
#define num2 "num2"
#define num1again "num1"
#define num3 "num3"
#define num4 "num4"
int main()
{
    Set set = {0};
    nob_sv_set_add(&set, sv_from_cstr(num1));
    nob_sv_set_add(&set, sv_from_cstr(num2));
    if (nob_sv_set_contains(&set, sv_from_cstr(num1again))) printf("contains num1again\n");
    if (nob_sv_set_contains(&set, sv_from_cstr(num1))) printf("contains num1\n");
    if (!nob_sv_set_contains(&set, sv_from_cstr(num3))) printf("no contains num3\n");
    nob_sv_set_add(&set, sv_from_cstr(num3));
    if (nob_sv_set_contains(&set, sv_from_cstr(num3))) printf("contains num3\n");
}
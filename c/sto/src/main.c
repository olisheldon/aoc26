#include "sto.h"
#define NOB_IMPLEMENTATION
#include "nob.h"


int main()
{
    int32_t* arr = NULL;
    arr_push(arr, 1);
    arr_push(arr, 2);
    arr_push(arr, 3);
    arr_push(arr, 4);
    arr_push(arr, 5);
    arr_print(arr);

    typedef struct {  
        int *items;  
        size_t count;  
        size_t capacity;  
    } Numbers;  
    
    Numbers xs = {0};  
    
    nob_da_append(&xs, 69);  
    nob_da_append(&xs, 420);  
    nob_da_append(&xs, 1337); 
    nob_da_foreach(int, x, &xs) {  
        // `x` here is a pointer to the current element. You can get its index by taking a difference  
        // between `x` and the start of the array which is `x.items`.  
        size_t index = x - xs.items;  
        nob_log(INFO, "%zu: %d", index, *x);  
    }
    printf("\n\n");
    nob_da_enumerate_foreach(int, i, x, &xs) {
        nob_log(INFO, "%zu: %d", i, *x);  
    }  


#define HAYSTACK "this is a sentence"
#define NEEDLE "sentencee"


    // Nob_String_View haystack = nob_sv_from_cstr(HAYSTACK);
    // Nob_String_View needle = nob_sv_from_cstr(NEEDLE);

    // if (nob_sv_contains(haystack, needle))
    // {
    //     printf("haystack contains needle\n");
    //     return 0;
    // }
    // printf("haystack does not contain needle\n");
    // return 1;


}
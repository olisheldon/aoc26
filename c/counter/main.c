#include <stdio.h>
#include "nob.h"

#define NOB_IMPLEMENTATION

int main()
{
	const char* file_path = "../../data/day1.txt";
	Nob_String_Builder sb = {0};
	if(!nob_read_entire_file(file_path, &sb)) return 0;


	// Nob_String_View sv = {0};
	return 0;
}

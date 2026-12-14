#define NOB_IMPLEMENTATION
#include "nob.h"

// Some folder paths that we use throughout the build process.
#define BUILD_FOLDER "./build/"
#define SRC_FOLDER   "./src/"



int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    {
        Nob_Cmd cmd = {0};
    
        nob_cmd_append(&cmd, "cc", "-ggdb", "-I../lib", "-Wall", "-Wextra", "-o", BUILD_FOLDER"main", SRC_FOLDER"main.c");
    
        if (!nob_cmd_run(&cmd)) return 1;
    }

    if (argc > 1)
    {
        const char* subCmd = nob_shift_args(&argc, &argv);
        if (0 == strcmp(subCmd, "run"))
        {
            Nob_Cmd cmd = {0};
            nob_cmd_append(&cmd, BUILD_FOLDER"./main");
            if (!nob_cmd_run(&cmd)) return 1;
        }
        else
        {
            nob_log(NOB_ERROR, "Unknown subcommand %s", subCmd);
            return 1;   
        }
    }


    return 0;
}

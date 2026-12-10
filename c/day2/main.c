#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <stdint.h>
#include <string.h>

static const char WAYPOINTS[] = "roygbv";

bool getWaypointIndex(const char* c, size_t* index)
{
    *index = 0;
    for (; *index < 6; ++(*index))
    {
        if (*c == WAYPOINTS[(*index)])
        {
            return true;
        }
    }
    return false;
}

int main()
{
    char* programBuf = 0;
    uint64_t length;
    FILE* file = fopen("../../data/day2.txt", "r");
    fseek(file, 0, SEEK_END);
    length = ftell (file);
    fseek(file, 0, SEEK_SET);
    programBuf = malloc(length);
    fread(programBuf, 1, length, file);
    fclose(file);
    
    
    uint64_t res = 0;

    size_t index = 0;
    char waypoint = WAYPOINTS[0];

    size_t targetIndex = 0;
    char targetWaypoint;
    for (size_t programIndex = 0; programIndex < length; ++programIndex)
    {
        targetWaypoint = programBuf[programIndex];
        if (!getWaypointIndex(&targetWaypoint, &targetIndex)) return 1;
        if (!getWaypointIndex(&waypoint, &index)) return 1;
        waypoint = WAYPOINTS[targetIndex];
        
        if (targetIndex == index) res += 6;
        else if (targetIndex > index) res += targetIndex - index;
        else res += 6 - (index - targetIndex);
    }
    printf("part1: %lu\n", res);

    return 0;
}
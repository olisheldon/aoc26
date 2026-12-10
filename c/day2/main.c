#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <stdint.h>
#include <string.h>

static const char WAYPOINTS[] = "roygbv";

bool getWaypointIndex(const char c, size_t* index)
{
    *index = 0;
    for (; *index < sizeof(WAYPOINTS) - 1; ++(*index))
    {
        if (c == WAYPOINTS[(*index)])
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
    
    {
        uint64_t res = 0;
    
        size_t index = 0;
        char waypoint = WAYPOINTS[0];
    
        size_t targetIndex = 0;
        char targetWaypoint;
        for (size_t programIndex = 0; programIndex < length; ++programIndex)
        {
            targetWaypoint = programBuf[programIndex];
            if (!getWaypointIndex(targetWaypoint, &targetIndex)) return 1;
            if (!getWaypointIndex(waypoint, &index)) return 1;
            waypoint = WAYPOINTS[targetIndex];
            
            if (targetIndex == index) res += sizeof(WAYPOINTS) - 1;
            else if (targetIndex > index) res += targetIndex - index;
            else res += sizeof(WAYPOINTS) - 1 - (index - targetIndex);
        }
        printf("part1: %lu\n", res);
    }
    
    {
        size_t freqs[sizeof(WAYPOINTS) - 1] = {0};
        size_t index;
        for (size_t i = 0; i < length; ++i)
        {
            if (!getWaypointIndex(programBuf[i], &index)) continue;
            freqs[index] += 1;
        }

        const size_t N = sizeof(WAYPOINTS) - 1;
        uint64_t res = 0;
        size_t prev = 0;

        for (size_t i = 0; i < N; ++i)
        {
            if (freqs[i] == 0) continue;

            size_t d = (i + N - prev) % N;
            res += d ? d : N;

            res += (uint64_t)N * (freqs[i] - 1);

            prev = i;
        }

        printf("part2: %lu\n", res);
    }
    return 0;
}
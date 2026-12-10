#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arr.h"

#define TREE '#'

typedef struct {
    int r;
    int c;
} Coord;

typedef enum {
    KERNEL_PLAIN,
    KERNEL_ROTATING
} KernelType;

typedef struct {
    char **lines;
    int rows;
    int cols;
} Grid;

static int kernel_variants(KernelType type, int n)
{
    return type == KERNEL_ROTATING ? n : 1;
}

static void kernel_coords(KernelType type, int n, int r, int c, int k, Coord out[4])
{
    if (type == KERNEL_PLAIN) {
        out[0] = (Coord){r,     c};
        out[1] = (Coord){r + n, c};
        out[2] = (Coord){r,     c + n};
        out[3] = (Coord){r + n, c + n};
    } else {
        out[0] = (Coord){r,         c + k};
        out[1] = (Coord){r + k,     c + n};
        out[2] = (Coord){r + n - k, c};
        out[3] = (Coord){r + n,     c + n - k};
    }
}

static Grid grid_parse(char *s)
{
    Grid g = {
        .lines = NULL,
        .rows = 0,
        .cols = 0
    };

    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r') s++;

    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' ||
                       s[len - 1] == '\n' || s[len - 1] == '\r'))
        s[--len] = '\0';

    char *line = s;
    while (line) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = '\0';

        size_t l = strlen(line);
        if (l > 0 && line[l - 1] == '\r') line[l - 1] = '\0';
        arr_push(g.lines, line);
        g.rows++;
        line = nl ? nl + 1 : NULL;
    }

    g.cols = g.rows > 0 ? (int)strlen(g.lines[0]) : 0;
    return g;
}

static int grid_in_range(const Grid *g, const Coord co[4])
{
    for (int i = 0; i < 4; i++) {
        if (co[i].r < 0 || co[i].r >= g->rows ||
            co[i].c < 0 || co[i].c >= g->cols)
            return 0;
    }
    return 1;
}

static int grid_is_square(const Grid *g, const Coord co[4])
{
    for (int i = 0; i < 4; i++) {
        if (g->lines[co[i].r][co[i].c] != TREE)
            return 0;
    }
    return 1;
}

static long grid_count_squares(const Grid *g, KernelType type)
{
    long res = 0;
    int min_dim = g->rows < g->cols ? g->rows : g->cols;

    for (int n = 1; n < min_dim; n++) {
        int variants = kernel_variants(type, n);
        for (int r = 0; r < g->rows; r++) {
            for (int c = 0; c < g->cols; c++) {
                for (int k = 0; k < variants; k++) {
                    Coord co[4];
                    kernel_coords(type, n, r, c, k, co);
                    if (grid_in_range(g, co))
                        res += grid_is_square(g, co);
                }
            }
        }
    }
    return res;
}

static char *read_file(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) {
        perror(path);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *buf = malloc(size + 1);
    size_t got = fread(buf, 1, size, f);
    buf[got] = '\0';
    fclose(f);
    return buf;
}

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "../../data/day3.txt";
    char *data = read_file(path);
    if (!data) return 1;

    const Grid g = grid_parse(data);

    printf("part1: %ld\n", grid_count_squares(&g, KERNEL_PLAIN));
    printf("part2: %ld\n", grid_count_squares(&g, KERNEL_ROTATING));

    const_arr_free(g.lines);
    free(data);
    return 0;
}

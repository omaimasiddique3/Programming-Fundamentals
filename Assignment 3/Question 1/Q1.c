/*
Programmer: Omaima Siddique
Section: BDS-1A
ROLL. No: 26K-2517
Q1: Convay Games of Life
*/


#include <stdio.h>
#include <stdlib.h>

// Allocate an N x N grid via double pointer
int **alloc_grid(int n) {
    int **g = (int **)malloc((size_t)n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        g[i] = (int *)calloc((size_t)n, sizeof(int));
    }
    return g;
}
void free_grid(int **g, int n) {
    for (int i = 0; i < n; i++) free(g[i]);
    free(g);
}

int count_neighbors(int **g, int n, int r, int c) {
    int cnt = 0;
    for (int dr = -1; dr <= 1; dr++)
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr, nc = c + dc;
            if (nr >= 0 && nr < n && nc >= 0 && nc < n) cnt += g[nr][nc];
        }
    return cnt;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening input file");
        return 1;
    }

    int n, gens;
    if (fscanf(fp, "%d %d", &n, &gens) != 2 || n <= 0 || gens < 0) {
        fprintf(stderr, "Invalid header in %s\n", argv[1]);
        fclose(fp);
        return 1;
    }

    int **curr = alloc_grid(n), **next = alloc_grid(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) fscanf(fp, "%d", &curr[i][j]);
    fclose(fp);

    for (int step = 0; step < gens; step++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int nb = count_neighbors(curr, n, i, j);
                // Live cell survives with 2 or 3 neighbors; dead cell born with 3
                next[i][j] = curr[i][j] ? (nb == 2 || nb == 3) : (nb == 3);
            }
        }
        int **tmp = curr; curr = next; next = tmp; 
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%d ", curr[i][j]);
        putchar('\n');
    }

    free_grid(curr, n);
    free_grid(next, n);
    return 0;
}
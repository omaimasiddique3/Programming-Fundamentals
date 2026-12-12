/*
Programmer: Omaima Siddique
Section: BDS-1A
ROLL. No: 26K-2517
Q4: Pentagon pattern printer (odd N)
 */
#include <stdio.h>

#define MAXN 49  
#define BG '.'

int main(void)
{
    char grid[2 * MAXN][4 * MAXN];
    int n;

    /* Ask the user for N and validate it */
    printf("Enter an odd value of N (3 to %d): ", MAXN);
    if (scanf("%d", &n) != 1 || n < 3 || n > MAXN || n % 2 == 0) {
        printf("Invalid input. N must be odd and between 3 and %d.\n", MAXN);
        return 1;
    }

    int rows = 2 * n - 1;          /* grid height */
    int cols = 4 * n - 3;          /* grid width  */
    int mid  = 2 * n - 2;          /* middle column (apex column) */

    /* Step 1: fill the whole grid with the background character */
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            grid[r][c] = BG;

    /* Step 2: upper half (rows 0 .. N-1): two sloping sides spreading 2 columns per row */
    for (int r = 0; r <= n - 1; r++) {
        grid[r][mid - 2 * r] = '*';        /* left side  */
        grid[r][mid + 2 * r] = '*';        /* right side */
    }

    /* Step 3: lower half (rows N .. 2N-2): sides come inward 1 column per row */
    for (int r = n; r <= rows - 1; r++) {
        int left = r - (n - 1);            /* left column on this row  */
        grid[r][left] = '*';
        grid[r][cols - 1 - left] = '*';    /* mirror image on the right */
    }

    /* Step 4: the base (last row) has N stars, one every 2 columns */
    for (int k = 0; k < n; k++)
        grid[rows - 1][(n - 1) + 2 * k] = '*';

    /* Step 5: print the grid */
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++)
            putchar(grid[r][c]);
        putchar('\n');
    }
    return 0;
}
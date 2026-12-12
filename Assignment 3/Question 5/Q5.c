/*
Programmer: Omaima Siddique
Section: BDS-1A
ROLL. No: 26K-2517
Q5: Star pattern printer
 */
#include <stdio.h>

#define MAXN 49
#define BG '.'

int main(void)
{
    char grid[3 * MAXN][4 * MAXN];
    int n;

    printf("Enter an odd value of N (3 to %d): ", MAXN);
    if (scanf("%d", &n) != 1 || n < 3 || n > MAXN || n % 2 == 0) {
        printf("Invalid input. N must be odd and between 3 and %d.\n", MAXN);
        return 1;
    }

    int rows = 3 * n - 2;            //grid height
    int cols = 4 * n - 3;            //grid width
    int mid  = 2 * n - 2;            //middle column
    int last = cols - 1;             //last column index = 4N-4

    
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            grid[r][c] = BG;

    
    
for (int r = 0; r <= n - 1; r++) {
    grid[r][mid - r] = '*';
    grid[r][mid + r] = '*';
}                            


for (int k = 0; k < n; k++) {
    grid[n - 1][k] = '*';
    grid[n - 1][last - k] = '*';
}                              
   
    for (int k = 1; k <= n - 1; k++) {
        grid[n - 1 + k][k] = '*';
        grid[n - 1 + k][last - k] = '*';
    }

    
    for (int j = 1; j <= n - 1; j++) {
        grid[2 * n - 2 + j][n - 1 - j] = '*';
        grid[2 * n - 2 + j][last - (n - 1 - j)] = '*';
    }

    
    for (int j = 1; j <= n - 2; j++) {
        grid[2 * n - 2 + j][2 * n - 1 - 2 * j] = '*';
        grid[2 * n - 2 + j][last - (2 * n - 1 - 2 * j)] = '*';
    }

    
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++)
            putchar(grid[r][c]);
        putchar('\n');
    }
    return 0;
}
/*
Programmer: Omaima Siddique
Section: BDS-1A
ROLL. No: 26K-2517
Q6: FIRST N RAMANUJAN–HARDY TAXICAB NUMBERS
*/


#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long ull;

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <N>\n", argv[0]);
        return 1;
    }
    int target = atoi(argv[1]);
    if (target < 1) {
        fprintf(stderr, "N must be >= 1.\n");
        return 1;
    }

    int found = 0;
    ull prev_printed = 0;

    
    for (ull maxA = 2; found < target; maxA++) {
        ull *cubes = malloc((maxA + 1) * sizeof(ull));
        for (ull i = 0; i <= maxA; i++) cubes[i] = i * i * i;

        
        for (ull a = 1; a <= maxA && found < target; a++) {
            for (ull b = a; b <= maxA && found < target; b++) {
                ull sum = cubes[a] + cubes[b];
                if (sum <= prev_printed) continue;

                int ways = 0;
                ull c1 = 0, d1 = 0, c2 = 0, d2 = 0;
                for (ull c = 1; c <= maxA; c++) {
                    if (cubes[c] * 2 > sum) break;
                    for (ull d = c; d <= maxA; d++) {
                        ull s2 = cubes[c] + cubes[d];
                        if (s2 == sum) {
                            ways++;
                            if (ways == 1) { c1 = c; d1 = d; }
                            else if (ways == 2) { c2 = c; d2 = d; }
                        } else if (s2 > sum) break;
                    }
                }

                if (ways >= 2 && a == c1 && b == d1) {
                    int smaller_exists = 0;
                    for (ull x = 1; x <= maxA && !smaller_exists; x++) {
                        for (ull y = x; y <= maxA; y++) {
                            ull cand = cubes[x] + cubes[y];
                            if (cand > prev_printed && cand < sum) {
                                int w = 0;
                                for (ull p = 1; p <= maxA; p++) {
                                    for (ull q = p; q <= maxA; q++) {
                                        ull t = cubes[p] + cubes[q];
                                        if (t == cand) w++;
                                        else if (t > cand) break;
                                    }
                                }
                                if (w >= 2) { smaller_exists = 1; break; }
                            }
                        }
                    }
                    if (!smaller_exists) {
                        found++;
                        prev_printed = sum;
                        printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                               found, sum, c1, d1, c2, d2);
                    }
                }
            }
        }
        free(cubes);
    }
    return 0;
}
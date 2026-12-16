#include <stdio.h>
using namespace std;

// Check if coordinates are within bounds
bool rangeCheck(int x, int y) {
    return x >= 0 && x <= 9 && y >= 0 && y <= 9;
}

int main() {
    int paper[10][10] = {0}; // Initialize paper grid to zero density

    // Read input and apply ink drops
    int x, y, size;
    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        switch(size) {
            case 1: // Small ink drop
                for (int dx = -1; dx <= 1; ++dx) {
                    for (int dy = -1; dy <= 1; ++dy) {
                        if (rangeCheck(x + dx, y + dy)) {
                            paper[x + dx][y + dy]++;
                        }
                    }
                }
                break;
            case 2: // Medium ink drop
                for (int dx = -1; dx <= 1; ++dx) {
                    for (int dy = -1; dy <= 1; ++dy) {
                        if (rangeCheck(x + dx, y + dy)) {
                            paper[x + dx][y + dy]++;
                        }
                    }
                }
                break;
            case 3: // Large ink drop
                for (int dx = -2; dx <= 2; ++dx) {
                    for (int dy = -2; dy <= 2; ++dy) {
                        if (rangeCheck(x + dx, y + dy)) {
                            paper[x + dx][y + dy]++;
                        }
                    }
                }
                break;
        }
    }

    // Calculate the number of cells with density 0 and find the max density
    int count = 0, maxDensity = -1;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (paper[i][j] == 0) {
                count++;
            }
            if (paper[i][j] > maxDensity) {
                maxDensity = paper[i][j];
            }
        }
    }

    // Output results
    printf("%d\n%d\n", count, maxDensity);
    return 0;
}

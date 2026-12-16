#include <stdio.h>

int main() {
    int paper[10][10] = {0};
    int x, y, size;

    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        if (x >= 0 && x < 10 && y >= 0 && y < 10) {
            paper[x][y]++;
            if (y > 0) paper[x][y-1]++;
            if (y < 9) paper[x][y+1]++;
            if (x > 0) paper[x-1][y]++;
            if (x < 9) paper[x+1][y]++;
        }
        if (size == 2 || size == 3) {
            if (x > 0 && y > 0) paper[x-1][y-1]++;
            if (x > 0 && y < 9) paper[x-1][y+1]++;
            if (x < 9 && y > 0) paper[x+1][y-1]++;
            if (x < 9 && y < 9) paper[x+1][y+1]++;
        }
        if (size == 3) {
            if (y > 1) paper[x][y-2]++;
            if (y < 8) paper[x][y+2]++;
            if (x > 1) paper[x-2][y]++;
            if (x < 8) paper[x+2][y]++;
        }
    }

    int count = 0, maxDensity = 0;
    for (int i = 0; i < 10; ++i) {
        for (int k = 0; k < 10; ++k) {
            if (paper[i][k] == 0) count++;
            if (paper[i][k] > maxDensity) maxDensity = paper[i][k];
        }
    }
    printf("%d\n%d\n", count, maxDensity);

    return 0;
}

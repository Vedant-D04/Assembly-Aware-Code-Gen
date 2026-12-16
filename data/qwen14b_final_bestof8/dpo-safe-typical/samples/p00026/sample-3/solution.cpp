#include <cstdio>
#include <cstdint>
#include <immintrin.h>

#define SIZE 10

int main() {
    int paper[SIZE][SIZE];
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            paper[i][j] = 0;
        }
    }

    int x, y, size;
    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        switch (size) {
        case 1:
            if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
                paper[x][y]++;
                if (y > 0) paper[x][y-1]++;
                if (y + 1 < SIZE) paper[x][y+1]++;
                if (x > 0) paper[x-1][y]++;
                if (x + 1 < SIZE) paper[x+1][y]++;
            }
            break;
        case 2:
            if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
                paper[x][y]++;
                if (x > 0 && y > 0) paper[x-1][y-1]++;
                if (y > 0) paper[x][y-1]++;
                if (x + 1 < SIZE && y > 0) paper[x+1][y-1]++;
                if (x > 0) paper[x-1][y]++;
                if (x + 1 < SIZE) paper[x+1][y]++;
                if (x > 0 && y + 1 < SIZE) paper[x-1][y+1]++;
                if (y + 1 < SIZE) paper[x][y+1]++;
                if (x + 1 < SIZE && y + 1 < SIZE) paper[x+1][y+1]++;
            }
            break;
        case 3:
            if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
                paper[x][y]++;
                if (x > 0 && y > 0) paper[x-1][y-1]++;
                if (y > 0) paper[x][y-1]++;
                if (x + 1 < SIZE && y > 0) paper[x+1][y-1]++;
                if (x > 0) paper[x-1][y]++;
                if (x + 1 < SIZE) paper[x+1][y]++;
                if (x > 0 && y + 1 < SIZE) paper[x-1][y+1]++;
                if (y + 1 < SIZE) paper[x][y+1]++;
                if (x + 1 < SIZE && y + 1 < SIZE) paper[x+1][y+1]++;
                if (y > 1) paper[x][y-2]++;
                if (x > 1) paper[x-2][y]++;
                if (x + 1 < SIZE && x + 2 < SIZE) paper[x+2][y]++;
                if (y + 1 < SIZE && y + 2 < SIZE) paper[x][y+2]++;
            }
            break;
        }
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            zero_count += (paper[i][j] == 0);
            if (paper[i][j] > max_density) {
                max_density = paper[i][j];
            }
        }
    }
    printf("%d\n%d\n", zero_count, max_density);

    return 0;
}

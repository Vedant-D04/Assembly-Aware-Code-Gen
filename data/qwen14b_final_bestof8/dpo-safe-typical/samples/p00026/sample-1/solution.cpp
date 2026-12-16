#include <stdio.h>

#define MAX_SIZE 10

inline bool rangeCheck(int x, int y) {
    return (x >= 0) & (x < MAX_SIZE) & (y >= 0) & (y < MAX_SIZE);
}

int main() {
    int paper[MAX_SIZE][MAX_SIZE] = {0};
    int x, y, size;

    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        switch (size) {
            case 1:
                paper[x][y]++;
                if (rangeCheck(x, y - 1)) paper[x][y - 1]++;
                if (rangeCheck(x, y + 1)) paper[x][y + 1]++;
                if (rangeCheck(x - 1, y)) paper[x - 1][y]++;
                if (rangeCheck(x + 1, y)) paper[x + 1][y]++;
                break;
            case 2:
                paper[x][y]++;
                if (rangeCheck(x - 1, y - 1)) paper[x - 1][y - 1]++;
                if (rangeCheck(x, y - 1)) paper[x][y - 1]++;
                if (rangeCheck(x + 1, y - 1)) paper[x + 1][y - 1]++;
                if (rangeCheck(x - 1, y)) paper[x - 1][y]++;
                if (rangeCheck(x + 1, y)) paper[x + 1][y]++;
                if (rangeCheck(x - 1, y + 1)) paper[x - 1][y + 1]++;
                if (rangeCheck(x, y + 1)) paper[x][y + 1]++;
                if (rangeCheck(x + 1, y + 1)) paper[x + 1][y + 1]++;
                break;
            case 3:
                paper[x][y]++;
                if (rangeCheck(x - 1, y - 1)) paper[x - 1][y - 1]++;
                if (rangeCheck(x, y - 1)) paper[x][y - 1]++;
                if (rangeCheck(x + 1, y - 1)) paper[x + 1][y - 1]++;
                if (rangeCheck(x - 1, y)) paper[x - 1][y]++;
                if (rangeCheck(x + 1, y)) paper[x + 1][y]++;
                if (rangeCheck(x - 1, y + 1)) paper[x - 1][y + 1]++;
                if (rangeCheck(x, y + 1)) paper[x][y + 1]++;
                if (rangeCheck(x + 1, y + 1)) paper[x + 1][y + 1]++;
                if (rangeCheck(x, y - 2)) paper[x][y - 2]++;
                if (rangeCheck(x - 2, y)) paper[x - 2][y]++;
                if (rangeCheck(x + 2, y)) paper[x + 2][y]++;
                if (rangeCheck(x, y + 2)) paper[x][y + 2]++;
                break;
        }
    }

    int count = 0, maxDensity = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int k = 0; k < MAX_SIZE; k++) {
            if (paper[i][k] == 0) count++;
            if (paper[i][k] > maxDensity) maxDensity = paper[i][k];
        }
    }
    printf("%d\n%d\n", count, maxDensity);

    return 0;
}

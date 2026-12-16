#include <stdio.h>

#define SIZE 10

void spreadInk(int paper[SIZE][SIZE], int x, int y, int size) {
    if (size == 1) {
        if (x >= 0 && x < SIZE) {
            if (y > 0) paper[x][y-1]++;
            if (y < SIZE-1) paper[x][y+1]++;
        }
        if (y >= 0 && y < SIZE) {
            if (x > 0) paper[x-1][y]++;
            if (x < SIZE-1) paper[x+1][y]++;
        }
        paper[x][y]++;
    } else if (size == 2) {
        if (x >= 0 && x < SIZE) {
            if (y > 1) paper[x][y-2]++;
            if (y > 0) paper[x][y-1]++;
            if (y < SIZE-1) paper[x][y+1]++;
            if (y < SIZE-2) paper[x][y+2]++;
        }
        if (y >= 0 && y < SIZE) {
            if (x > 1) paper[x-2][y]++;
            if (x > 0) paper[x-1][y]++;
            if (x < SIZE-1) paper[x+1][y]++;
            if (x < SIZE-2) paper[x+2][y]++;
        }
        if (x > 0 && x < SIZE-1 && y > 0 && y < SIZE-1) {
            paper[x-1][y-1]++;
            paper[x+1][y-1]++;
            paper[x-1][y+1]++;
            paper[x+1][y+1]++;
        }
        paper[x][y]++;
    } else if (size == 3) {
        if (x >= 0 && x < SIZE) {
            if (y > 2) paper[x][y-2]++;
            if (y > 1) paper[x][y-1]++;
            if (y > 0) paper[x][y-1]++;
            if (y < SIZE-1) paper[x][y+1]++;
            if (y < SIZE-2) paper[x][y+2]++;
        }
        if (y >= 0 && y < SIZE) {
            if (x > 2) paper[x-2][y]++;
            if (x > 1) paper[x-1][y]++;
            if (x > 0) paper[x-1][y]++;
            if (x < SIZE-1) paper[x+1][y]++;
            if (x < SIZE-2) paper[x+2][y]++;
        }
        if (x > 0 && x < SIZE-1 && y > 0 && y < SIZE-1) {
            paper[x-1][y-1]++;
            paper[x+1][y-1]++;
            paper[x-1][y+1]++;
            paper[x+1][y+1]++;
        }
        if (x > 1 && x < SIZE-2 && y > 1 && y < SIZE-2) {
            paper[x-2][y-2]++;
            paper[x+2][y-2]++;
            paper[x-2][y+2]++;
            paper[x+2][y+2]++;
        }
        paper[x][y]++;
    }
}

int main() {
    int paper[SIZE][SIZE] = {0};
    int x, y, size;

    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        spreadInk(paper, x, y, size);
    }

    int zeroCount = 0, maxDensity = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (paper[i][j] == 0) zeroCount++;
            if (paper[i][j] > maxDensity) maxDensity = paper[i][j];
        }
    }

    printf("%d\n%d\n", zeroCount, maxDensity);

    return 0;
}

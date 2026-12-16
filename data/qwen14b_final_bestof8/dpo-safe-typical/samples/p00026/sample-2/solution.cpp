#include <stdio.h>

int main() {
    int paper[10][10] = {0};
    int x, y, size;

    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        if (x >= 0 && x <= 9 && y >= 0 && y <= 9) {
            paper[x][y]++;
            if (size > 1) {
                if (y > 0) paper[x][y - 1]++;
                if (y < 9) paper[x][y + 1]++;
                if (size > 2) {
                    if (x > 0) {
                        paper[x - 1][y]++;
                        if (y > 0) paper[x - 1][y - 1]++;
                        if (y < 9) paper[x - 1][y + 1]++;
                        if (size == 3) {
                            if (y > 1) paper[x][y - 2]++;
                            if (x > 1) paper[x - 2][y]++;
                            if (y < 8) paper[x][y + 2]++;
                        }
                    }
                    if (x < 9) {
                        paper[x + 1][y]++;
                        if (y > 0) paper[x + 1][y - 1]++;
                        if (y < 9) paper[x + 1][y + 1]++;
                        if (size == 3) {
                            if (y > 1) paper[x][y - 2]++;
                            if (x < 8) paper[x + 2][y]++;
                            if (y < 8) paper[x][y + 2]++;
                        }
                    }
                }
            }
        }
    }

    int count = 0, max_density = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (paper[i][j] == 0) count++;
            if (paper[i][j] > max_density) max_density = paper[i][j];
        }
    }

    printf("%d\n%d\n", count, max_density);

    return 0;
}

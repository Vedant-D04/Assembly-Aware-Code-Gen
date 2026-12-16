#include <stdio.h>

int main() {
    int paper[10][10] = {0};
    int x, y, size;
    
    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        switch (size) {
            case 1:
                paper[x][y]++;
                if (x > 0) paper[x-1][y]++;
                if (x < 9) paper[x+1][y]++;
                if (y > 0) paper[x][y-1]++;
                if (y < 9) paper[x][y+1]++;
                break;
            case 2:
                paper[x][y]++;
                if (x > 0) {
                    if (y > 0) paper[x-1][y-1]++;
                    paper[x-1][y]++;
                    if (y < 9) paper[x-1][y+1]++;
                }
                if (y > 0) paper[x][y-1]++;
                if (y < 9) paper[x][y+1]++;
                if (x < 9) {
                    if (y > 0) paper[x+1][y-1]++;
                    paper[x+1][y]++;
                    if (y < 9) paper[x+1][y+1]++;
                }
                break;
            case 3:
                paper[x][y]++;
                if (x > 0) {
                    if (y > 0) paper[x-1][y-1]++;
                    paper[x-1][y]++;
                    if (y < 9) paper[x-1][y+1]++;
                }
                if (y > 0) paper[x][y-1]++;
                if (y < 9) paper[x][y+1]++;
                if (x < 9) {
                    if (y > 0) paper[x+1][y-1]++;
                    paper[x+1][y]++;
                    if (y < 9) paper[x+1][y+1]++;
                }
                if (x > 1) paper[x-2][y]++;
                if (x < 8) paper[x+2][y]++;
                if (y > 1) paper[x][y-2]++;
                if (y < 8) paper[x][y+2]++;
                break;
        }
    }

    int count = 0, maxDensity = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (paper[i][j] == 0) count++;
            if (paper[i][j] > maxDensity) maxDensity = paper[i][j];
        }
    }
    
    printf("%d\n%d\n", count, maxDensity);
    
    return 0;
}

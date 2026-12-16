#include <cstdio>
#include <algorithm>
using namespace std;

void applyInk(int paper[10][10], int x, int y, int size) {
    const int offsets[3][9] = {
        {0}, // Small
        {-1, 0, 1}, // Medium
        {-2, -1, 0, 1, 2} // Large
    };

    for (int dx : offsets[size-1]) {
        for (int dy : offsets[size-1]) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                paper[nx][ny]++;
            }
        }
    }
}

int main() {
    int paper[10][10] = {};
    int x, y, size;

    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        applyInk(paper, x, y, size);
    }

    int zeroCount = 0, maxDensity = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            zeroCount += (paper[i][j] == 0);
            maxDensity = max(maxDensity, paper[i][j]);
        }
    }

    printf("%d\n%d\n", zeroCount, maxDensity);
    return 0;
}

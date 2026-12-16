#include <stdio.h>
#include <vector>
#include <algorithm>

using namespace std;

const int SIZE = 10;

void applyInk(int paper[SIZE][SIZE], int x, int y, int size) {
    const vector<pair<int, int>> offsets[] = {
        {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}}, // Small
        {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}}, // Medium
        {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}, {0, 2}, {0, -2}, {2, 0}, {-2, 0}} // Large
    };

    for (const auto& offset : offsets[size - 1]) {
        int nx = x + offset.first;
        int ny = y + offset.second;
        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
            paper[nx][ny]++;
        }
    }
}

int main() {
    int paper[SIZE][SIZE] = {0};
    int x, y, size;

    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        applyInk(paper, x, y, size);
    }

    int zeroCount = 0;
    int maxDensity = 0;

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (paper[i][j] == 0) {
                zeroCount++;
            }
            maxDensity = max(maxDensity, paper[i][j]);
        }
    }

    printf("%d\n%d\n", zeroCount, maxDensity);

    return 0;
}

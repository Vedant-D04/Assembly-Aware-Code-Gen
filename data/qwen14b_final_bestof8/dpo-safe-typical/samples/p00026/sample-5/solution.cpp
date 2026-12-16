#include <cstdio>
using namespace std;

constexpr int sizeX = 10;
constexpr int sizeY = 10;
constexpr int offsetX[] = {-2, -1, 0, 1, 2};
constexpr int offsetY[] = {-2, -1, 0, 1, 2};

int main() {
    int paper[sizeX][sizeY] = {0};
    int x, y, size;
    
    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        for (int dx = 0; dx < 5; ++dx) {
            for (int dy = 0; dy < 5; ++dy) {
                int nx = x + offsetX[dx];
                int ny = y + offsetY[dy];
                if (nx >= 0 && nx < sizeX && ny >= 0 && ny < sizeY) {
                    int incr = (abs(dx) > 1 || abs(dy) > 1) ? 1 : size;
                    paper[nx][ny] += incr;
                }
            }
        }
    }

    int countZero = 0;
    int maxDensity = 0;
    for (int i = 0; i < sizeX; ++i) {
        for (int j = 0; j < sizeY; ++j) {
            countZero += (paper[i][j] == 0);
            maxDensity = max(maxDensity, paper[i][j]);
        }
    }

    printf("%d\n%d\n", countZero, maxDensity);
    return 0;
}

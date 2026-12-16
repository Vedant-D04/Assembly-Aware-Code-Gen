#include <immintrin.h>
#include <stdio.h>

void initPaper(int paper[10][10]) {
    __m128i zero = _mm_setzero_si128();
    for (int i = 0; i < 10; i += 4) {
        for (int j = 0; j < 10; j++) {
            _mm_storeu_si128((__m128i*)&paper[i][j], zero);
            _mm_storeu_si128((__m128i*)&paper[i + 1][j], zero);
            _mm_storeu_si128((__m128i*)&paper[i + 2][j], zero);
            _mm_storeu_si128((__m128i*)&paper[i + 3][j], zero);
        }
    }
}

int main() {
    int paper[10][10];
    initPaper(paper);

    int x, y, size;
    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        switch (size) {
            case 1: {
                static const int offsets[] = {0, -1, 1, -10, 10};
                for (int i = 0; i < 5; i++) {
                    int nx = x + offsets[i];
                    int ny = y + offsets[i + 1];
                    if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                        paper[nx][ny]++;
                    }
                }
                break;
            }
            case 2: {
                static const int offsets[] = {-1, -1, 0, -1, 1, -1, -1, 0, 1, -1, -1, 1, 0, 1, 1, 1, 0, -2, 0, 2};
                for (int i = 0; i < 20; i += 2) {
                    int nx = x + offsets[i];
                    int ny = y + offsets[i + 1];
                    if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                        paper[nx][ny]++;
                    }
                }
                break;
            }
            case 3: {
                static const int offsets[] = {-1, -1, 0, -1, 1, -1, -1, 0, 1, -1, -1, 1, 0, 1, 1, 1, 0, -2, 0, 2, -2, 0, 2, 0, -2, 0, 2};
                for (int i = 0; i < 28; i += 2) {
                    int nx = x + offsets[i];
                    int ny = y + offsets[i + 1];
                    if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                        paper[nx][ny]++;
                    }
                }
                break;
            }
        }
    }

    int count = 0, maxDensity = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (paper[i][j] == 0) {
                count++;
            }
            if (paper[i][j] > maxDensity) {
                maxDensity = paper[i][j];
            }
        }
    }
    printf("%d\n%d\n", count, maxDensity);

    return 0;
}

#include <iostream>
#include <immintrin.h>

using namespace std;

void updatePaper(__m256i* paper, int x, int y, int size) {
    switch (size) {
        case 1:
            if (y > 0) paper[x + (y - 1) / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 0, 0, 1 << ((y - 1) % 4));
            if (y < 9) paper[x + (y + 1) / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 0, 0, 1 << ((y + 1) % 4));
            if (x > 0) paper[(x - 1) + y / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 0, 0, 1 << (y % 4));
            if (x < 9) paper[(x + 1) + y / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 0, 0, 1 << (y % 4));
            break;
        case 2:
            if (y > 0) paper[x + (y - 1) / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 0, 1 << ((y - 1) % 4), 1 << ((y - 1) % 4));
            if (y < 9) paper[x + (y + 1) / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 0, 1 << ((y + 1) % 4), 1 << ((y + 1) % 4));
            if (x > 0) paper[(x - 1) + y / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 1 << (y % 4), 1 << (y % 4), 0);
            if (x < 9) paper[(x + 1) + y / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 1 << (y % 4), 1 << (y % 4), 0);
            break;
        case 3:
            if (y > 0) paper[x + (y - 1) / 4] += _mm256_set_epi32(0, 0, 0, 0, 1 << ((y - 1) % 4), 1 << ((y - 1) % 4), 1 << ((y - 1) % 4), 1 << ((y - 1) % 4));
            if (y < 9) paper[x + (y + 1) / 4] += _mm256_set_epi32(0, 0, 0, 0, 1 << ((y + 1) % 4), 1 << ((y + 1) % 4), 1 << ((y + 1) % 4), 1 << ((y + 1) % 4));
            if (x > 0) paper[(x - 1) + y / 4] += _mm256_set_epi32(0, 0, 0, 1 << (y % 4), 1 << (y % 4), 1 << (y % 4), 1 << (y % 4), 0);
            if (x < 9) paper[(x + 1) + y / 4] += _mm256_set_epi32(0, 0, 0, 1 << (y % 4), 1 << (y % 4), 1 << (y % 4), 1 << (y % 4), 0);
            break;
    }
    paper[x + y / 4] += _mm256_set_epi32(0, 0, 0, 0, 0, 0, 0, 1 << (y % 4));
}

int main() {
    __m256i paper[25];
    for (int i = 0; i < 25; i++) paper[i] = _mm256_setzero_si256();

    int x, y, size;
    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        updatePaper(paper, x, y, size);
    }

    int minDensity = INT_MAX, maxDensity = INT_MIN;
    for (int i = 0; i < 25; i++) {
        int temp[8];
        _mm256_storeu_si256((__m256i*)temp, paper[i]);
        for (int j = 0; j < 8; j++) {
            if (temp[j] != 0) {
                minDensity = min(minDensity, temp[j]);
                maxDensity = max(maxDensity, temp[j]);
            }
        }
    }

    int zeroCount = 100 - minDensity;
    printf("%d\n%d\n", zeroCount, maxDensity);

    return 0;
}

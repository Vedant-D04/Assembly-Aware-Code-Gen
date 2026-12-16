#include <immintrin.h>
#include <stdio.h>

typedef __m256i v8si;

inline void updateDensity(v8si& d, int x, int y, int size, v8si* paper) {
    if (size == 1) {
        d = _mm256_add_epi32(d, _mm256_set1_epi32(1));
        if (y > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x][y-1]));
        if (y < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x][y+1]));
        if (x > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x-1][y]));
        if (x < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x+1][y]));
    } else if (size == 2) {
        d = _mm256_add_epi32(d, _mm256_set1_epi32(1));
        if (x > 0 && y > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x-1][y-1]));
        if (y > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x][y-1]));
        if (x < 9 && y > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x+1][y-1]));
        if (x > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x-1][y]));
        if (x < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x+1][y]));
        if (x > 0 && y < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x-1][y+1]));
        if (y < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x][y+1]));
        if (x < 9 && y < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x+1][y+1]));
    } else {
        d = _mm256_add_epi32(d, _mm256_set1_epi32(1));
        if (x > 0 && y > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x-1][y-1]));
        if (y > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x][y-1]));
        if (x < 9 && y > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x+1][y-1]));
        if (x > 0) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x-1][y]));
        if (x < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x+1][y]));
        if (x > 0 && y < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x-1][y+1]));
        if (y < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x][y+1]));
        if (x < 9 && y < 9) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x+1][y+1]));
        if (y > 1) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x][y-2]));
        if (x > 1) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x-2][y]));
        if (x < 8) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x+2][y]));
        if (y < 8) d = _mm256_add_epi32(d, _mm256_loadu_si256((__m256i*)&paper[x][y+2]));
    }
}

int main() {
    int paper[10][10];
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            paper[i][j] = 0;
        }
    }

    int x, y, size;
    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        v8si d = _mm256_setzero_si256();
        updateDensity(d, x, y, size, paper);
        for (int i = 0; i < 8; ++i) {
            paper[x][y+i] = _mm256_extract_epi32(d, i);
        }
    }

    int zeroCount = 0, maxDensity = 0;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (paper[i][j] == 0) zeroCount++;
            if (paper[i][j] > maxDensity) maxDensity = paper[i][j];
        }
    }
    printf("%d\n%d\n", zeroCount, maxDensity);
    return 0;
}

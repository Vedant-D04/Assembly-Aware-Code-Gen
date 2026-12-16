#include <stdio.h>
#include <immintrin.h>

#define SIZE 10

void apply_ink(int* paper, int x, int y, int size) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) return;

    __m256i zero = _mm256_setzero_si256();
    __m256i one = _mm256_set1_epi32(1);
    __m256i two = _mm256_set1_epi32(2);
    __m256i three = _mm256_set1_epi32(3);

    int* row = &paper[y * SIZE];

    switch (size) {
        case 1:
            row[x] += 1;
            break;
        case 2:
            row[x] += 1;
            if (x > 0) row[x - 1] += 1;
            if (x < SIZE - 1) row[x + 1] += 1;
            if (y > 0) paper[(y - 1) * SIZE + x] += 1;
            if (y < SIZE - 1) paper[(y + 1) * SIZE + x] += 1;
            break;
        case 3:
            row[x] += 1;
            if (x > 0) row[x - 1] += 1;
            if (x < SIZE - 1) row[x + 1] += 1;
            if (y > 0) paper[(y - 1) * SIZE + x] += 1;
            if (y < SIZE - 1) paper[(y + 1) * SIZE + x] += 1;
            if (x > 1) row[x - 2] += 1;
            if (x < SIZE - 2) row[x + 2] += 1;
            if (y > 1) paper[(y - 2) * SIZE + x] += 1;
            if (y < SIZE - 2) paper[(y + 2) * SIZE + x] += 1;
            break;
    }
}

int main() {
    int paper[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int k = 0; k < SIZE; k++) {
            paper[i][k] = 0;
        }
    }

    int x, y, size;
    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        apply_ink((int*)paper, x, y, size);
    }

    int count = 0, max_density = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int k = 0; k < SIZE; k++) {
            if (paper[i][k] == 0) count++;
            if (paper[i][k] > max_density) max_density = paper[i][k];
        }
    }

    printf("%d\n%d\n", count, max_density);

    return 0;
}

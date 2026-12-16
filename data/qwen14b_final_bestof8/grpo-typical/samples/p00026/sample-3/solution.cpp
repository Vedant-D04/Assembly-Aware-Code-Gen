#include <stdio.h>
#include <immintrin.h>

int main() {
    int paper[10][10] = {0};
    int x, y, size;

    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        switch (size) {
            case 1: {
                paper[x][y]++;
                if (y > 0) paper[x][y-1]++;
                if (y < 9) paper[x][y+1]++;
                if (x > 0) paper[x-1][y]++;
                if (x < 9) paper[x+1][y]++;
                break;
            }
            case 2: {
                paper[x][y]++;
                if (x > 0 && y > 0) paper[x-1][y-1]++;
                if (y > 0) paper[x][y-1]++;
                if (x < 9 && y > 0) paper[x+1][y-1]++;
                if (x > 0) paper[x-1][y]++;
                if (x < 9) paper[x+1][y]++;
                if (x > 0 && y < 9) paper[x-1][y+1]++;
                if (y < 9) paper[x][y+1]++;
                if (x < 9 && y < 9) paper[x+1][y+1]++;
                break;
            }
            case 3: {
                paper[x][y]++;
                if (x > 0 && y > 0) paper[x-1][y-1]++;
                if (y > 0) paper[x][y-1]++;
                if (x < 9 && y > 0) paper[x+1][y-1]++;
                if (x > 0) paper[x-1][y]++;
                if (x < 9) paper[x+1][y]++;
                if (x > 0 && y < 9) paper[x-1][y+1]++;
                if (y < 9) paper[x][y+1]++;
                if (x < 9 && y < 9) paper[x+1][y+1]++;
                if (y > 1) paper[x][y-2]++;
                if (x > 1) paper[x-2][y]++;
                if (x < 8) paper[x+2][y]++;
                if (y < 8) paper[x][y+2]++;
                break;
            }
        }
    }

    int zero_count = 0;
    int max_density = 0;
    for (int i = 0; i < 10; i++) {
        __m128i row = _mm_loadu_si128((__m128i*)&paper[i]);
        for (int k = 0; k < 10; k += 4) {
            __m128i mask = _mm_cmpgt_epi32(row, _mm_setzero_si128());
            zero_count += 4 - _mm_popcnt_u32(_mm_movemask_epi8(mask));
            max_density = _mm_extract_epi32(_mm_max_epu32(max_density, row), 0);
            row = _mm_srli_si128(row, 4);
        }
    }

    printf("%d\n%d\n", zero_count, max_density);

    return 0;
}

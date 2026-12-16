#include <cstdio>
#include <immintrin.h>

using namespace std;

const int SIZE = 10;

void applyInk(unsigned char paper[SIZE][SIZE], int x, int y, int size) {
    paper[x][y]++;
    switch(size) {
        case 1:
            if (x > 0) paper[x-1][y]++;
            if (x < SIZE-1) paper[x+1][y]++;
            if (y > 0) paper[x][y-1]++;
            if (y < SIZE-1) paper[x][y+1]++;
            break;
        case 2:
            if (x > 0) {
                if (y > 0) paper[x-1][y-1]++;
                paper[x-1][y]++;
                if (y < SIZE-1) paper[x-1][y+1]++;
            }
            if (y > 0) paper[x][y-1]++;
            if (y < SIZE-1) paper[x][y+1]++;
            if (x < SIZE-1) {
                if (y > 0) paper[x+1][y-1]++;
                paper[x+1][y]++;
                if (y < SIZE-1) paper[x+1][y+1]++;
            }
            break;
        case 3:
            if (x > 0) {
                if (y > 1) paper[x-1][y-2]++;
                if (y > 0) paper[x-1][y-1]++;
                paper[x-1][y]++;
                if (y < SIZE-1) paper[x-1][y+1]++;
                if (y < SIZE-2) paper[x-1][y+2]++;
            }
            if (y > 1) paper[x][y-2]++;
            if (y > 0) paper[x][y-1]++;
            if (y < SIZE-1) paper[x][y+1]++;
            if (y < SIZE-2) paper[x][y+2]++;
            if (x < SIZE-1) {
                if (y > 1) paper[x+1][y-2]++;
                if (y > 0) paper[x+1][y-1]++;
                paper[x+1][y]++;
                if (y < SIZE-1) paper[x+1][y+1]++;
                if (y < SIZE-2) paper[x+1][y+2]++;
            }
            break;
    }
}

int main() {
    unsigned char paper[SIZE][SIZE] = {0};
    int x, y, size;

    while (scanf("%d,%d,%d", &x, &y, &size) != EOF) {
        applyInk(paper, x, y, size);
    }

    int count = 0, maxDensity = 0;

    for (int i = 0; i < SIZE; ++i) {
        __m128i zero = _mm_setzero_si128();
        __m128i max = zero;
        for (int j = 0; j < SIZE; j += 16) {
            __m128i row = _mm_loadu_si128((__m128i*)&paper[i][j]);
            __m128i mask = _mm_cmpeq_epi8(row, zero);
            count += _mm_popcnt_u32(_mm_movemask_epi8(mask));
            max = _mm_max_epu8(max, row);
        }
        maxDensity = maxDensity > max ? maxDensity : max;
    }

    printf("%d\n%d\n", count, maxDensity);

    return 0;
}

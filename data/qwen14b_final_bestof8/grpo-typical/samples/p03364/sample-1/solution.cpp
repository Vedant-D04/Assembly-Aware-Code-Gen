#include <cstdio>
#include <cstring>
#include <emmintrin.h> // SSE2

using namespace std;

const int MAX_N = 300;
char s[MAX_N][MAX_N];
int ans = 0, n;

inline void transform(const int A, const int B) {
    bool f = true;
    for (int i = 0; i < n; ++i) {
        __m128i row1 = _mm_loadu_si128((__m128i*)&s[(i + A) % n][0]);
        __m128i row2 = _mm_loadu_si128((__m128i*)&s[(i + B) % n][0]);
        __m128i cmp_mask = _mm_cmpeq_epi8(row1, row2);
        int mask = _mm_movemask_epi8(cmp_mask);
        if (mask != 0xFFFF) {
            f = false;
            break;
        }
    }
    if (f) ans++;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        scanf("%s", s[i]);
    }

    for (int A = 0; A < n; ++A) {
        for (int B = 0; B < n; ++B) {
            transform(A, B);
        }
    }

    printf("%d\n", ans);

    return 0;
}

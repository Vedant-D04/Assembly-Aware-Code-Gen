#include <cstdio>
#include <immintrin.h>

using namespace std;

char s[600][301];

int main() {
    int n, ans = 0, i, j, k;
    
    scanf("%d", &n);
    
    for (i = 0; i < n; i++) scanf("%s", s[i]);
    
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) s[i + n][j] = s[i][j];
    }
    
    for (i = 0; i < n; i++) {
        bool f = true;
        
        for (j = 0; j < n; j++) {
            for (k = 0; k < n; k += 4) {
                __m128i v1 = _mm_loadu_si128((__m128i*)&s[i + j][k]);
                __m128i v2 = _mm_loadu_si128((__m128i*)&s[i + k][j]);
                __m128i cmp = _mm_cmpeq_epi8(v1, v2);
                int mask = _mm_movemask_epi8(cmp);
                if (mask != 0xFFFF) {
                    f = false;
                    break;
                }
            }
            if (!f) break;
        }
        
        if (f) ans += n;
    }
    
    printf("%d\n", ans);
    
    return 0;
}

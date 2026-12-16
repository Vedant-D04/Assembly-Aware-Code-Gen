#include <cstdio>
#include <immintrin.h>

const int N = 1000000;
bool isPrime[N] = {false};

void sieve() {
    __m256i ones = _mm256_set1_epi32(1);
    for (int i = 2; i * i < N; ++i) {
        if (isPrime[i]) continue;
        int start = i * i;
        for (int j = start; j < N; j += i) {
            isPrime[j] = true;
        }
    }
}

int countPairs(int n) {
    int cnt = 0;
    for (int i = 2; i <= n / 2; ++i) {
        if (!isPrime[i] && !isPrime[n - i]) {
            ++cnt;
        }
    }
    return cnt;
}

int main() {
    int n;
    sieve();
    while (scanf("%d", &n) == 1 && n != 0) {
        printf("%d\n", countPairs(n));
    }
    return 0;
}

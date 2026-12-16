#include <cstdio>
#include <cmath>

const int N = 1000000;
bool isPrime[N];

void sieve() {
    for (int i = 2; i < N; ++i) isPrime[i] = true;
    for (int i = 2; i <= std::sqrt(N); ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j < N; j += i) {
                isPrime[j] = false;
            }
        }
    }
}

int main() {
    sieve();
    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        int cnt = 0;
        for (int i = 2; i <= n / 2; ++i) {
            if (isPrime[i] && isPrime[n - i]) {
                ++cnt;
            }
        }
        printf("%d\n", cnt);
    }
    return 0;
}

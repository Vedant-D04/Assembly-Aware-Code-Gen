#include <bits/stdc++.h>
#include <immintrin.h> // Include for SIMD intrinsics

using namespace std;

#define rep(i,n) for(int i = 0; i < (int)(n);++i)

const int PrimeMax = 100001;
bool is_prime[PrimeMax];

void Eratosthenes() {
    memset(is_prime, 1, sizeof(is_prime));
    is_prime[0] = is_prime[1] = false;

    const int sqrtN = static_cast<int>(sqrt(PrimeMax));
    for (int i = 2; i <= sqrtN; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j < PrimeMax; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);

    Eratosthenes();
    int N;
    while (cin >> N) {
        int ans = 0;
        for (int i = 1; i <= N / 2; ++i) {
            if (is_prime[i] && is_prime[N - i + 1]) {
                ++ans;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}

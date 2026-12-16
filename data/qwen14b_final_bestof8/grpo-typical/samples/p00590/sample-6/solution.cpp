#include <iostream>
#include <vector>
#include <immintrin.h>

using namespace std;

const int PrimeMax = 100001;
bool is_prime[PrimeMax];

void Eratosthenes(int N) {
    for (int i = 0; i < N; ++i) {
        is_prime[i] = true;
    }
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i < N; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j < N; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    Eratosthenes(PrimeMax);

    while (cin >> N) {
        int ans = 0;
        for (int i = 1; i <= N / 2; ++i) {
            if (is_prime[i] && is_prime[N + 1 - i]) {
                ++ans;
            }
        }
        cout << ans << '\n';
    }

    return 0;
}

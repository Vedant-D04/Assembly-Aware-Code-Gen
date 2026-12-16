#include <bits/stdc++.h>
using namespace std;

#define rep(i, n) for(int i = 0; i < (int)(n); ++i)
#define REP(i, a, b) for(int i = (a); i < (int)(b); ++i)

const int PrimeMax = 100001;
bool is_prime[PrimeMax];

void Eratosthenes(int N) {
    fill(is_prime, is_prime + N, true);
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
    cin.tie(0);
    ios::sync_with_stdio(false);
    Eratosthenes(PrimeMax);
    int N;
    while (cin >> N) {
        int ans = 0;
        REP(i, 1, N + 1) {
            if (is_prime[i] && is_prime[N + 1 - i]) {
                ++ans;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}

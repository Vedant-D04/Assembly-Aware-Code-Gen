#include <bits/stdc++.h>
using namespace std;

#define rep(i, n) for(int i = 0; i < (int)(n); ++i)
#define REP(i, a, b) for(int i = (a); i < (int)(b); ++i)

using ll = long long;

const int PrimeMax = 10001;
bool is_prime[PrimeMax];

void Eratosthenes(int N) {
    fill_n(is_prime, N + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= N; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= N; j += i) {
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
        if (N > 1 && is_prime[2] && is_prime[N - 1]) ++ans;
        if (N > 2 && is_prime[3] && is_prime[N - 2]) ++ans;
        if (N > 3 && is_prime[5] && is_prime[N - 4]) ++ans;
        if (N > 4 && is_prime[7] && is_prime[N - 6]) ++ans;
        if (N > 5) {
            for (int i = 11; i <= N / 2; i += 2) {
                if (is_prime[i] && is_prime[N - i]) ans += 2;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}

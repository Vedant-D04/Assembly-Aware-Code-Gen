#include <bits/stdc++.h>
using namespace std;

#define rep(i,n) for(int i = 0; i < (int)(n);++i)
#define REP(i,a,b) for(int i = (a);i < (int)(b);++i)

using ll = long long;

const int PrimeMax = 100001;
bool is_prime[PrimeMax];

void Eratosthenes(int N) {
    for (int i = 2; i < N; ++i) {
        is_prime[i] = true;
    }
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
    ll N;
    Eratosthenes(PrimeMax);
    while (cin >> N) {
        ll ans = 0;
        REP(i, 1, N + 1) {
            if (is_prime[i] && is_prime[N + 1 - i]) {
                ++ans;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}

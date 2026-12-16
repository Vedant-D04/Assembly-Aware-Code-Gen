#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MAXN = 1e6 + 5;
ll spf[MAXN];

void sieve() {
    for (ll i = 1; i < MAXN; ++i) spf[i] = i;
    for (ll i = 2; i < MAXN; ++i) {
        if (spf[i] == i) {
            for (ll j = i * i; j < MAXN; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll N;
    cin >> N;
    sieve();
    int cnt = 0;
    while (N > 1) {
        ll p = spf[N];
        int n = 1;
        while (N % (p * p) == 0) {
            N /= p;
            ++n;
        }
        while (N % p == 0) {
            ++cnt;
            N /= p;
        }
    }
    cout << cnt << '\n';
    return 0;
}

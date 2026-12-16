#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000;
int spf[MAXN]; // smallest prime factor

void sieve() {
    for (int i = 1; i < MAXN; i++) spf[i] = i;
    for (int i = 2; i < MAXN; i++) {
        if (spf[i] == i) {
            for (int j = i*i; j < MAXN; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}

int prime_factorize(int n) {
    int cnt = 0;
    while (n != 1) {
        int p = spf[n];
        int exp = 0;
        while (n % p == 0) {
            n /= p;
            exp++;
        }
        cnt += exp;
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    sieve();

    long long N;
    cin >> N;

    int cnt = 0;
    for (int p = 2; (long long)p * p <= N; p++) {
        if (N % p == 0) {
            int exp = 0;
            while (N % p == 0) {
                N /= p;
                exp++;
            }
            int n = 1;
            while (exp - n >= 0) {
                cnt++;
                exp -= n;
                n++;
            }
        }
    }
    if (N > 1) cnt++;

    cout << cnt << '\n';
    return 0;
}

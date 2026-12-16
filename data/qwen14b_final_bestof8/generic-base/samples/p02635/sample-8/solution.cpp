#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

// Function to compute x^y % p
int power(int x, int y, int p) {
    int res = 1;
    x = x % p;
    while (y > 0) {
        if (y & 1)
            res = (res * x) % p;
        y = y >> 1;
        x = (x * x) % p;
    }
    return res;
}

// Function to compute nCr % p
int nCr(int n, int r, int p) {
    if (r == 0 || r == n)
        return 1;
    if (r > n)
        return 0;
    long long fac[n + 1];
    fac[0] = 1;
    for (int i = 1; i <= n; i++)
        fac[i] = fac[i - 1] * i % p;
    long long invfac[n + 1];
    invfac[n] = power(fac[n], p - 2, p);
    for (int i = n - 1; i >= 0; i--)
        invfac[i] = invfac[i + 1] * (i + 1) % p;
    return fac[n] * invfac[r] % p * invfac[n - r] % p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    string S;
    int K;
    cin >> S >> K;

    int ones = 0;
    for (char c : S)
        if (c == '1')
            ones++;

    int zeros = S.size() - ones;
    int result = nCr(S.size(), ones, MOD);

    cout << result << "\n";

    return 0;
}

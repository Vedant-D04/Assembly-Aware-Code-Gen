#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;

// Modular multiplication without overflow
ll mulmod(ll a, ll b) {
    ll res = 0;
    a %= MOD;
    while (b) {
        if (b & 1) res = (res + a) % MOD;
        a = (2 * a) % MOD;
        b >>= 1;
    }
    return res;
}

// Fast exponentiation for modular multiplicative inverse
ll powmod(ll a, ll b) {
    ll res = 1;
    a %= MOD;
    while (b) {
        if (b & 1) res = mulmod(res, a);
        a = mulmod(a, a);
        b >>= 1;
    }
    return res;
}

template <typename T>
class BIT {
public:
    vector<T> data;
    int n;
    BIT() {}
    BIT(int n_) {
        n = n_;
        data.assign(n, T(0));
    }
    // v[a] += w
    void add(int a, T w) {
        for (int x = a; x < n; x |= x + 1) data[x] = (data[x] + w + MOD) % MOD;
    }
    // sum of v[i] for i in [0, a)
    T sum(int a) {
        T ret = 0;
        for (int x = a - 1; x >= 0; x = (x & (x + 1)) - 1) {
            ret = (ret + data[x]) % MOD;
        }
        return ret;
    }
};

#define MAX_N 100010
ll S[MAX_N];
int N;

int main() {
    ll A, B;
    cin >> N >> A >> B;
    if (B < A) swap(A, B);

    S[0] = -B;
    for (int i = 1; i <= N; ++i) {
        cin >> S[i];
    }

    for (int i = 1; i + 2 <= N; ++i) {
        if (S[i + 2] < S[i] + A) {
            cout << 0 << '\n';
            return 0;
        }
    }

    BIT<ll> bit(N + 1);
    bit.add(0, 1);

    int l = 0, r = 1;
    for (int i = 1; i <= N; ++i) {
        while (S[r] + B <= S[i]) ++r;
        bit.add(i, bit.sum(r));
        if (S[i] < S[i - 1] + A) {
            while (l < i - 1) {
                bit.add(l, -bit.sum(l + 1));
                ++l;
            }
        }
    }

    cout << bit.sum(N + 1) << '\n';

    return 0;
}

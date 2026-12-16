#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr ll MOD = 1000000007;

template <typename T>
class BIT {
public:
    vector<T> data;
    int n;
    BIT(int n_) : n(n_), data(n_, T(0)) {}
    void add(int a, T w) {
        for (int x = a; x < n; x |= x + 1) {
            data[x] = (data[x] + w) % MOD;
        }
    }
    T sum(int a) {
        T ret = 0;
        for (int x = a - 1; x >= 0; x = (x & (x + 1)) - 1) {
            ret = (ret + data[x]) % MOD;
        }
        return ret;
    }
};

constexpr int MAX_N = 100010;
ll S[MAX_N];
int N;

inline ll mod(ll x) {
    return x >= MOD ? x - MOD : x;
}

inline ll mul_mod(ll a, ll b) {
    return ((a % MOD) * (b % MOD)) % MOD;
}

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

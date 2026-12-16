#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

ll modpow(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    vector<int> black_positions;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') {
            black_positions.push_back(i);
        }
    }

    int num_black = black_positions.size();
    if (num_black % 2 != 0) {
        cout << "0\n";
        return 0;
    }

    int num_pairs = num_black / 2;
    ll result = 1;

    for (int i = 0; i < num_pairs; ++i) {
        int left = black_positions[2 * i];
        int right = black_positions[2 * i + 1];
        result = (result * (right - left)) % MOD;
    }

    result = modpow(result, num_pairs, MOD);
    cout << result << "\n";

    return 0;
}

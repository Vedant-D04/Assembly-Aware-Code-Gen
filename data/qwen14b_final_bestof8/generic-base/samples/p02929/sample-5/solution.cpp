#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

ll modPow(ll base, ll exp) {
    ll result = 1;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<int> black_positions;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') {
            black_positions.push_back(i);
        }
    }

    int K = black_positions.size();
    if (K % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    K /= 2;

    ll result = 1;
    for (int i = 1; i <= K; ++i) {
        result = (result * i) % MOD;
    }
    result = modPow(result, MOD - 2);

    for (int i = 0; i < K; ++i) {
        int len = black_positions[2 * i + 1] - black_positions[2 * i] + 1;
        result = (result * modPow(len, MOD - 2)) % MOD;
    }

    cout << result << endl;

    return 0;
}

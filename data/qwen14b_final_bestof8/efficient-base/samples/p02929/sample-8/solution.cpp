#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

ll modpow(ll base, ll exp) {
    ll res = 1;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    int B_count = 0;
    for (char c : S) {
        if (c == 'B') B_count++;
    }

    if (B_count != N) {
        cout << "0\n";
        return 0;
    }

    vector<int> positions;
    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'B') positions.push_back(i);
    }

    int ways = 1;
    for (int i = 0; i < N; ++i) {
        ways = ways * (positions[i + 1] - positions[i] - 1) % MOD;
    }

    cout << ways << "\n";

    return 0;
}

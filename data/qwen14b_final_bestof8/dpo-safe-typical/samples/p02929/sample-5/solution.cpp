#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    cin >> N;
    string S;
    cin >> S;

    if (S[0] == 'W' || S[2 * N - 1] == 'W') {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> B(2 * N + 1);
    B[0] = 1;
    for (int i = 1; i <= 2 * N; ++i) {
        if (i == 1 || S[i - 1] != S[i - 2]) {
            B[i] = B[i - 1];
        } else {
            B[i] = -B[i - 1];
        }
    }

    long long count = 0;
    long long ans = 1;
    for (int i = 1; i <= 2 * N; ++i) {
        if (B[i] == 1) {
            count += 1;
        } else {
            ans = (ans * count) % MOD;
            count -= 1;
        }
    }

    if (count != 0) {
        cout << 0 << '\n';
        return 0;
    }

    for (int i = 1; i <= N; ++i) {
        ans = (ans * i) % MOD;
    }

    cout << ans << '\n';
    return 0;
}

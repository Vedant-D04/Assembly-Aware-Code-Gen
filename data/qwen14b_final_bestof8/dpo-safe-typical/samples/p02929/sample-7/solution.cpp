#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    string s;
    cin >> s;

    if (s[0] == 'W' || s[2 * N - 1] == 'W') {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> b(2 * N);
    b[0] = 1;
    for (int i = 1; i < 2 * N; ++i) {
        if (s[i - 1] == s[i]) {
            b[i] = b[i - 1] * (-1);
        } else {
            b[i] = b[i - 1];
        }
    }

    long long count = 1;
    long long ans = 1;
    for (int i = 1; i < 2 * N; ++i) {
        if (b[i] == 1) {
            count++;
        } else {
            ans = (ans * count) % MOD;
            count--;
        }
    }

    if (count != 0) {
        cout << 0 << '\n';
        return 0;
    }

    long long fact = 1;
    for (int i = 1; i <= N; ++i) {
        fact = (fact * i) % MOD;
    }

    cout << ans << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    string S;
    cin >> S;

    if (S[0] == 'W' || S[2 * N - 1] == 'W') {
        cout << 0 << '\n';
        return 0;
    }

    int sign = 1;
    long long count = 1;
    long long result = 1;

    for (int i = 1; i < 2 * N; ++i) {
        if (S[i] != S[i - 1]) {
            sign *= -1;
        }
        if (sign == 1) {
            count++;
        } else {
            result = (result * count) % MOD;
            count--;
        }
    }

    if (count != 0) {
        cout << 0 << '\n';
        return 0;
    }

    for (int i = 1; i <= N; ++i) {
        result = (result * i) % MOD;
    }

    cout << result << '\n';
}

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    int lcm = (N * M) / __gcd(N, M);
    int len = lcm / N;
    bool possible = true;

    vector<char> good_string(lcm);

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < len; ++j) {
            if (good_string[i * len + j] == 0) {
                good_string[i * len + j] = S[i];
            } else if (good_string[i * len + j] != S[i]) {
                possible = false;
                break;
            }
        }
        if (!possible) break;
    }

    len = lcm / M;
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < len; ++j) {
            if (good_string[i * len + j] == 0) {
                good_string[i * len + j] = T[i];
            } else if (good_string[i * len + j] != T[i]) {
                possible = false;
                break;
            }
        }
        if (!possible) break;
    }

    if (!possible) {
        cout << "-1\n";
    } else {
        cout << lcm << "\n";
    }

    return 0;
}

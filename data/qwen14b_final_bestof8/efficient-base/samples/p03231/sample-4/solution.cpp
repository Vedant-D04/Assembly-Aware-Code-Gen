#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Calculate the least common multiple (LCM) of N and M
    long long lcm = (N * M) / __gcd(N, M);

    // Check if we can form a good string of length lcm
    bool possible = true;
    for (int i = 0; i < lcm / N; ++i) {
        if (S[i % N] != T[i % M]) {
            possible = false;
            break;
        }
    }

    if (!possible) {
        cout << -1 << '\n';
    } else {
        cout << lcm << '\n';
    }

    return 0;
}

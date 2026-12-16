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

    // Check if we can form a good string with this LCM length
    bool possible = true;
    for (long long i = 0; i < lcm; ++i) {
        char c1 = S[i % N];
        char c2 = T[i % M];
        if (c1 != c2) {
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

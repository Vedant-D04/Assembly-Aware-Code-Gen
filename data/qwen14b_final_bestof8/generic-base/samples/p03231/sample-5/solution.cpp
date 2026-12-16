#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Calculate the least common multiple (LCM) of N and M
    long long lcm = (N * M) / __gcd(N, M);

    // Check if we can construct the good string
    bool possible = true;
    for (int i = 0; i < N; ++i) {
        if (S[i] != T[i % M]) {
            possible = false;
            break;
        }
    }

    if (!possible) {
        cout << -1 << endl;
    } else {
        cout << lcm << endl;
    }

    return 0;
}

#include <iostream>
#include <string>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Compute the least common multiple (LCM) of N and M
    long long lcm = (N * M) / __gcd(N, M);

    // Check if we can construct the good string
    vector<char> candidate(lcm);
    bool possible = true;

    for (int i = 0; i < N; ++i) {
        int pos = i * (lcm / N);
        if (candidate[pos] == '\0') {
            candidate[pos] = S[i];
        } else if (candidate[pos] != S[i]) {
            possible = false;
            break;
        }
    }

    for (int i = 0; i < M; ++i) {
        int pos = i * (lcm / M);
        if (candidate[pos] == '\0') {
            candidate[pos] = T[i];
        } else if (candidate[pos] != T[i]) {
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

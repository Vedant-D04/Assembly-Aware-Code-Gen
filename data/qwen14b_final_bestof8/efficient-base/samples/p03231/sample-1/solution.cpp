#include <iostream>
#include <string>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    string S, T;
    cin >> S >> T;

    // Find the least common multiple (LCM) of N and M
    long long lcm = (N * M) / __gcd(N, M);

    // Check if we can form the good string
    bool can_form = true;

    // Check for string S
    for (int i = 0; i < N && can_form; ++i) {
        for (int j = i; j < lcm; j += N) {
            if (S[i] != T[j % M]) {
                can_form = false;
                break;
            }
        }
    }

    // Check for string T
    for (int i = 0; i < M && can_form; ++i) {
        for (int j = i; j < lcm; j += M) {
            if (T[i] != S[j % N]) {
                can_form = false;
                break;
            }
        }
    }

    if (can_form) {
        cout << lcm << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}

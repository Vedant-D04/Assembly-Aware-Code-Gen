#include <iostream>
#include <string>
#include <numeric>

using namespace std;

int main() {
    int N, M;
    string S, T;
    cin >> N >> M >> S >> T;

    // Calculate the least common multiple (LCM) of N and M
    long long L = lcm(N, M);

    // Check if we can construct the good string
    bool possible = true;
    for (long long i = 0; i < L / N; ++i) {
        if (S[i % N] != T[i % M]) {
            possible = false;
            break;
        }
    }

    // Output the result
    if (possible) {
        cout << L << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}

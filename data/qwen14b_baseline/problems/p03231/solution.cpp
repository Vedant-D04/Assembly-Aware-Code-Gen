#include <iostream>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Function to compute the greatest common divisor (GCD)
    auto gcd = [](int a, int b) {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    };

    // Compute the least common multiple (LCM) of N and M
    int LCM = (N * M) / gcd(N, M);

    // Check if we can construct a good string of length LCM
    bool possible = true;
    vector<char> X(LCM);

    // Fill the positions corresponding to S
    for (int i = 0; i < N; ++i) {
        int pos = i * (LCM / N);
        if (X[pos] != '\0' && X[pos] != S[i]) {
            possible = false;
            break;
        }
        X[pos] = S[i];
    }

    // Fill the positions corresponding to T
    for (int i = 0; i < M; ++i) {
        int pos = i * (LCM / M);
        if (X[pos] != '\0' && X[pos] != T[i]) {
            possible = false;
            break;
        }
        X[pos] = T[i];
    }

    // Output the result
    if (possible) {
        cout << LCM << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}

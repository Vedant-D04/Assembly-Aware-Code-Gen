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
    int lcm = (N * M) / gcd(N, M);

    // Check if we can construct a good string of length lcm
    bool possible = true;
    for (int i = 0; i < lcm; ++i) {
        if (i % N == 0 && S[i / N] != T[i / M]) {
            possible = false;
            break;
        }
        if (i % M == 0 && T[i / M] != S[i / N]) {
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

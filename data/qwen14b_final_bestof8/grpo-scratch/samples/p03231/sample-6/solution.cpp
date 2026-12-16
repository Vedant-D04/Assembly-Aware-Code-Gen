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

    // Function to compute the greatest common divisor
    auto gcd = [](int a, int b) { return b == 0 ? a : gcd(b, a % b); };

    // Compute the least common multiple of N and M
    long long lcm = static_cast<long long>(N) * M / gcd(N, M);

    // Check if a good string can exist
    bool possible = true;
    for (int i = 0; i < lcm; ++i) {
        if (i % N == 0 && i % M == 0) {
            if (S[i / N] != T[i / M]) {
                possible = false;
                break;
            }
        }
    }

    // Output the result
    if (!possible) {
        cout << "-1" << endl;
    } else {
        cout << lcm << endl;
    }

    return 0;
}

#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>
#include <vector>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Function to compute the greatest common divisor (GCD)
    auto gcd = [](int a, int b) -> int {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    };

    // Compute the least common multiple (LCM) of N and M
    int lcm = (N * M) / gcd(N, M);

    // Check if a good string can exist
    bool possible = true;
    for (int i = 0; i < N && possible; ++i) {
        for (int j = 0; j < M && possible; ++j) {
            if (S[i] != T[j]) {
                possible = false;
            }
        }
    }

    if (!possible) {
        cout << -1 << endl;
    } else {
        cout << lcm << endl;
    }

    return 0;
}

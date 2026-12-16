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
    auto gcd = [](int a, int b) -> int {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    };

    // Function to check if a string is a good string
    auto isGoodString = [&](int L) -> bool {
        if (L % N != 0 || L % M != 0) return false;
        int stepN = L / N;
        int stepM = L / M;
        vector<char> X(L);
        for (int i = 0; i < N; ++i) {
            if (S[i] != X[i * stepN]) return false;
        }
        for (int i = 0; i < M; ++i) {
            if (T[i] != X[i * stepM]) return false;
        }
        return true;
    };

    // Find the least common multiple (LCM) of N and M
    int lcm = (N * M) / gcd(N, M);

    // Check if there exists a good string of length lcm
    if (isGoodString(lcm)) {
        cout << lcm << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}

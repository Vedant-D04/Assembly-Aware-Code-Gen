#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

// Function to compute the Greatest Common Divisor (GCD)
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Compute the GCD of N and M
    int LCM = (N * M) / gcd(N, M);

    // Check if we can form the good string
    bool can_form = true;

    // Check for string S
    vector<int> s_positions;
    for (int i = 0; i < N; ++i) {
        s_positions.push_back(i * (LCM / N));
    }
    for (int i = 0; i < N; ++i) {
        if (S[i] != T[s_positions[i] / (LCM / M)]) {
            can_form = false;
            break;
        }
    }

    // Check for string T
    vector<int> t_positions;
    for (int i = 0; i < M; ++i) {
        t_positions.push_back(i * (LCM / M));
    }
    for (int i = 0; i < M; ++i) {
        if (T[i] != S[t_positions[i] / (LCM / N)]) {
            can_form = false;
            break;
        }
    }

    if (!can_form) {
        cout << "-1" << endl;
    } else {
        cout << LCM << endl;
    }

    return 0;
}

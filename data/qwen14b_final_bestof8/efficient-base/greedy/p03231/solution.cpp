#include <iostream>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Function to compute the greatest common divisor
    auto gcd = [](int a, int b) {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    };

    // Compute the least common multiple of N and M
    int lcm = (N * M) / gcd(N, M);

    // Check if we can form the string S from the first part
    bool can_form_S = true;
    for (int i = 0; i < N; ++i) {
        if (S[i] != T[i * (lcm / M)]) {
            can_form_S = false;
            break;
        }
    }

    // Check if we can form the string T from the second part
    bool can_form_T = true;
    for (int i = 0; i < M; ++i) {
        if (T[i] != S[i * (lcm / N)]) {
            can_form_T = false;
            break;
        }
    }

    if (can_form_S && can_form_T) {
        cout << lcm << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}

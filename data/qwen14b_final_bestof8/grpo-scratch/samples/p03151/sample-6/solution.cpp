#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    std::vector<long long> A(N), B(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        std::cin >> B[i];
    }

    long long total_A = 0;
    long long total_B = 0;
    std::vector<int> diff;

    for (int i = 0; i < N; ++i) {
        total_A += A[i];
        total_B += B[i];
        if (A[i] < B[i]) {
            diff.push_back(B[i] - A[i]);
        }
    }

    if (total_A < total_B) {
        std::cout << "-1\n";
        return 0;
    }

    std::sort(diff.begin(), diff.end(), std::greater<int>());

    long long excess = total_A - total_B;
    int changes = 0;

    for (int d : diff) {
        if (excess >= d) {
            excess -= d;
            ++changes;
        } else {
            break;
        }
    }

    if (excess > 0) {
        std::cout << "-1\n";
    } else {
        std::cout << changes << "\n";
    }

    return 0;
}

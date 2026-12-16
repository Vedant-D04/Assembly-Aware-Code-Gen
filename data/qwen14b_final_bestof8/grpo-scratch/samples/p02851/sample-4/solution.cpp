#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, K;
    std::cin >> N >> K;

    std::vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    std::unordered_map<int, int> remainder_count;
    remainder_count[0] = 1; // To handle subarrays starting from index 0

    long long current_sum = 0;
    long long valid_subsequences = 0;

    for (int i = 0; i < N; ++i) {
        current_sum += A[i];
        int current_remainder = current_sum % K;
        int required_remainder = (current_remainder - (i + 1) + K) % K;

        if (remainder_count.find(required_remainder) != remainder_count.end()) {
            valid_subsequences += remainder_count[required_remainder];
        }

        remainder_count[current_remainder]++;
    }

    std::cout << valid_subsequences << std::endl;

    return 0;
}

#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long N, K;
    std::cin >> N >> K;

    std::vector<long long> A(N);
    for (long long i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    std::unordered_map<long long, long long> remainder_count;
    remainder_count[0] = 1; // Base case for prefix sum 0

    long long current_sum = 0;
    long long result = 0;

    for (long long i = 0; i < N; ++i) {
        current_sum += A[i];
        long long current_remainder = current_sum % K;
        long long target_remainder = (current_remainder - i - 1 + K) % K;
        
        if (remainder_count.find(target_remainder) != remainder_count.end()) {
            result += remainder_count[target_remainder];
        }
        
        remainder_count[current_remainder]++;
    }

    std::cout << result << std::endl;

    return 0;
}

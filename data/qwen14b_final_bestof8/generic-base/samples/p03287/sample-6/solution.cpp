#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    long long M;
    std::cin >> N >> M;

    std::vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    std::unordered_map<long long, long long> prefix_mod_count;
    prefix_mod_count[0] = 1;

    long long current_sum = 0;
    long long result = 0;

    for (int i = 0; i < N; ++i) {
        current_sum += A[i];
        current_sum %= M;
        if (current_sum < 0) current_sum += M;

        if (prefix_mod_count.find(current_sum) != prefix_mod_count.end()) {
            result += prefix_mod_count[current_sum];
        }
        prefix_mod_count[current_sum]++;
    }

    std::cout << result << '\n';
    return 0;
}

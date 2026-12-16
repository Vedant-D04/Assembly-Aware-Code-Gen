#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    long long N, M;
    std::cin >> N >> M;
    std::vector<long long> A(N);
    for(auto &a : A) std::cin >> a;

    std::unordered_map<long long, long long> prefix_count;
    prefix_count[0] = 1;
    long long current_sum = 0;
    long long result = 0;

    for(long long i = 0; i < N; ++i) {
        current_sum += A[i];
        long long mod = (current_sum % M + M) % M;
        if(prefix_count.find(mod) != prefix_count.end()) {
            result += prefix_count[mod];
        }
        prefix_count[mod]++;
    }

    std::cout << result << std::endl;
    return 0;
}

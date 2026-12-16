#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    long long N, K;
    std::cin >> N >> K;
    
    std::vector<long long> A(N);
    for(auto &a : A) std::cin >> a;

    long long ans = 0;
    long long current_sum = 0;
    std::unordered_map<long long, long long> count;
    count[0] = 1; // Initialize with prefix sum 0 having one occurrence

    for(long long i = 0; i < N; ++i) {
        current_sum += A[i];
        long long needed = current_sum % K - (i + 1) % K;
        if(needed < 0) needed += K;
        if(count.find(needed) != count.end()) {
            ans += count[needed];
        }
        count[current_sum % K]++;
    }

    std::cout << ans << std::endl;
    return 0;
}

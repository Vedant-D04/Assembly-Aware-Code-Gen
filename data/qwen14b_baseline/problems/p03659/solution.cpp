#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

int main() {
    int N;
    std::cin >> N;
    std::vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }
    
    std::sort(a.begin(), a.end());
    
    long long total_sum = 0;
    for (long long num : a) {
        total_sum += num;
    }
    
    long long min_diff = std::abs(total_sum - 2 * a[0]);
    long long current_sum = 0;
    
    for (int i = 0; i < N - 1; ++i) {
        current_sum += a[i];
        long long diff = std::abs(total_sum - 2 * current_sum);
        if (diff < min_diff) {
            min_diff = diff;
        }
    }
    
    std::cout << min_diff << std::endl;
    
    return 0;
}

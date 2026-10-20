#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i] >> b[i];
    }
    
    long long total_sleep = 0, total_awake = 0;
    for (int i = 0; i < n; ++i) {
        total_sleep += a[i];
        total_awake += b[i];
    }
    
    long long max_early_wakeups = 0;
    for (int i = 0; i < n; ++i) {
        long long remaining_sleep = total_sleep - a[i];
        long long remaining_awake = total_awake - b[i];
        if (remaining_sleep <= 10800 && remaining_awake >= 10800) {
            max_early_wakeups++;
        }
    }
    
    std::cout << max_early_wakeups << std::endl;
    
    return 0;
}

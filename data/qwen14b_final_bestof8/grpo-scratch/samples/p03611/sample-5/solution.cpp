#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }
    
    std::unordered_map<int, int> freq;
    
    for (int i = 0; i < N; ++i) {
        // Increment frequency for a_i
        freq[a[i] + 1]++;
        // Decrement frequency for a_i
        freq[a[i] - 1]++;
        // Do nothing for a_i
        freq[a[i]]++;
    }
    
    int max_count = 0;
    for (const auto& pair : freq) {
        max_count = std::max(max_count, pair.second);
    }
    
    std::cout << max_count << std::endl;
    
    return 0;
}

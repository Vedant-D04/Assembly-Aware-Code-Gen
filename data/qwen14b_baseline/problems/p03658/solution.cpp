#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, K;
    std::cin >> N >> K;
    
    std::vector<int> lengths(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> lengths[i];
    }
    
    // Sort the lengths in descending order
    std::sort(lengths.begin(), lengths.end(), std::greater<int>());
    
    // Sum the first K elements to get the maximum possible length
    int max_length = 0;
    for (int i = 0; i < K; ++i) {
        max_length += lengths[i];
    }
    
    std::cout << max_length << std::endl;
    
    return 0;
}

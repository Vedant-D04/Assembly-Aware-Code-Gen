#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<int> a(N);
    for (int &x : a) {
        std::cin >> x;
    }
    
    std::unordered_map<int, int> frequency;
    
    // Calculate the frequency of each number
    for (int x : a) {
        frequency[x]++;
    }
    
    // Calculate the frequency of each number after adding/subtracting 1
    std::unordered_map<int, int> freq_plus_one, freq_minus_one;
    for (const auto &pair : frequency) {
        int num = pair.first;
        int count = pair.second;
        
        freq_plus_one[num + 1] += count;
        freq_minus_one[num - 1] += count;
    }
    
    int max_count = 0;
    
    // Find the maximum frequency among original, plus one, and minus one frequencies
    for (const auto &pair : frequency) {
        max_count = std::max(max_count, pair.second);
    }
    for (const auto &pair : freq_plus_one) {
        max_count = std::max(max_count, pair.second);
    }
    for (const auto &pair : freq_minus_one) {
        max_count = std::max(max_count, pair.second);
    }
    
    std::cout << max_count << std::endl;
    
    return 0;
}

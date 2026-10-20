#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, L;
    std::cin >> N >> L;
    
    std::vector<std::string> strings(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> strings[i];
    }
    
    // Sort the strings lexicographically
    std::sort(strings.begin(), strings.end());
    
    // Concatenate the sorted strings
    std::string result;
    for (const auto& str : strings) {
        result += str;
    }
    
    // Output the result
    std::cout << result << std::endl;
    
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> w(n);
    
    for (int i = 0; i < n; ++i) {
        std::cin >> w[i];
    }
    
    // Sort the array to easily find the smallest and largest elements
    std::sort(w.begin(), w.end());
    
    int min_cost = 0;
    // Swap the smallest and largest elements until the array is sorted
    for (int i = 0; i < n / 2; ++i) {
        min_cost += w[i] + w[n - 1 - i];
    }
    
    std::cout << min_cost << std::endl;
    
    return 0;
}

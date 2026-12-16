#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> w(n);
    
    for(int i = 0; i < n; ++i) {
        std::cin >> w[i];
    }
    
    // Sort the array
    std::sort(w.begin(), w.end());
    
    long long min_cost = 0;
    for(int i = 0; i < n / 2; ++i) {
        min_cost += w[i] + w[n - i - 1];
    }
    
    std::cout << min_cost << std::endl;
    
    return 0;
}

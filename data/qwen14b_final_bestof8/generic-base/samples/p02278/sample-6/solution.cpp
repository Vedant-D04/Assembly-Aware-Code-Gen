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
    
    // Sort the array
    std::sort(w.begin(), w.end());
    
    long long cost = 0;
    // Calculate the minimal cost
    for (int i = 0; i < n - 1; ++i) {
        cost += w[i] + w[i + 1];
    }
    
    std::cout << cost << std::endl;
    return 0;
}

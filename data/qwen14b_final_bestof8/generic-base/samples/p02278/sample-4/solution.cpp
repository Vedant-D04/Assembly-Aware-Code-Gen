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
    
    std::sort(w.begin(), w.end());
    
    long long cost = 0;
    for (int i = 0; i < n; ++i) {
        cost += w[i] * (n - 1 - i);
    }
    
    std::cout << cost << std::endl;
    
    return 0;
}

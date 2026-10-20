#include <iostream>
#include <vector>

int main() {
    int n, k, m;
    while (std::cin >> n >> k >> m) {
        if (n == 0 && k == 0 && m == 0) break;
        
        std::vector<int> stones(n);
        for (int i = 0; i < n; ++i) {
            stones[i] = i + 1;
        }
        
        int index = m - 1;
        int remaining = n;
        
        while (remaining > 1) {
            index = (index + k - 1) % remaining;
            stones.erase(stones.begin() + index);
            --remaining;
        }
        
        std::cout << stones[0] << std::endl;
    }
    
    return 0;
}

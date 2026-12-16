#include <iostream>
#include <vector>

int main() {
    int n, k;
    while (std::cin >> n >> k) {
        if (n == 0 && k == 0) break;
        
        std::vector<int> fridge(k);
        for (int i = 0; i < k; ++i) {
            std::cin >> fridge[i];
        }
        
        bool possible = true;
        for (int i = 0; i < n; ++i) {
            std::vector<int> requirement(k);
            for (int j = 0; j < k; ++j) {
                std::cin >> requirement[j];
                fridge[j] -= requirement[j];
                if (fridge[j] < 0) {
                    possible = false;
                    break;
                }
            }
            if (!possible) break;
        }
        
        std::cout << (possible ? "Yes" : "No") << '\n';
    }
    return 0;
}

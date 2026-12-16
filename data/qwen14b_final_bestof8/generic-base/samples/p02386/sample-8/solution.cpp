#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> dices(n, std::vector<int>(6));
    
    for (auto& dice : dices) {
        for (auto& face : dice) {
            std::cin >> face;
        }
        std::sort(dice.begin(), dice.end());
    }
    
    std::sort(dices.begin(), dices.end());
    
    bool all_different = true;
    for (int i = 1; i < n; ++i) {
        if (dices[i] == dices[i-1]) {
            all_different = false;
            break;
        }
    }
    
    std::cout << (all_different ? "Yes" : "No") << std::endl;
    return 0;
}

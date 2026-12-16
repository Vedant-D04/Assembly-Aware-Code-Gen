#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> dice(n, std::vector<int>(6));
    
    for (auto& die : dice) {
        for (auto& face : die) {
            std::cin >> face;
        }
        std::sort(die.begin(), die.end());
    }
    
    std::sort(dice.begin(), dice.end());
    
    for (int i = 1; i < n; ++i) {
        if (dice[i] == dice[i - 1]) {
            std::cout << "No\n";
            return 0;
        }
    }
    
    std::cout << "Yes\n";
    return 0;
}

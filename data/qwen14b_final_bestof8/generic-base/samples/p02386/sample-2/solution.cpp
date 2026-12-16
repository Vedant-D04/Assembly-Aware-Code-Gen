#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::unordered_set<std::string> seen;

    for (int i = 0; i < n; ++i) {
        std::vector<int> dice(6);
        for (int &face : dice) {
            std::cin >> face;
        }
        std::sort(dice.begin(), dice.end());
        std::string key(24, ' ');
        for (int j = 0; j < 6; ++j) {
            for (int k = 0; k < 4; ++k) {
                key[j * 4 + k] = '0' + dice[j];
                std::rotate(dice.begin() + j, dice.begin() + j + 1, dice.begin() + j + 2);
            }
            std::rotate(dice.begin() + j, dice.begin() + j + 5, dice.begin() + j + 6);
        }
        if (!seen.insert(key).second) {
            std::cout << "No\n";
            return 0;
        }
    }
    std::cout << "Yes\n";
    return 0;
}

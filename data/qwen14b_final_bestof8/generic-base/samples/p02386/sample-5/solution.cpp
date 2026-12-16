#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    
    std::unordered_set<std::string> seen_dices;
    
    for (int i = 0; i < n; ++i) {
        std::vector<int> dice(6);
        for (auto &face : dice) {
            std::cin >> face;
        }
        
        // Sort the faces to normalize the dice representation
        std::sort(dice.begin(), dice.end());
        
        // Create a string representation of the sorted dice
        std::string dice_str;
        for (const auto &face : dice) {
            dice_str += std::to_string(face) + " ";
        }
        
        // Check if this dice configuration has been seen before
        if (!seen_dices.insert(dice_str).second) {
            std::cout << "No\n";
            return 0;
        }
    }
    
    std::cout << "Yes\n";
    return 0;
}

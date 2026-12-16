#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

int main() {
    int n;
    std::cin >> n;
    
    std::unordered_set<std::string> unique_dices;
    
    for (int i = 0; i < n; ++i) {
        std::vector<int> dice(6);
        for (int j = 0; j < 6; ++j) {
            std::cin >> dice[j];
        }
        
        // Sort the dice faces to normalize them
        std::sort(dice.begin(), dice.end());
        
        // Create a string representation of the sorted dice
        std::string dice_str;
        for (int face : dice) {
            dice_str += std::to_string(face) + ' ';
        }
        
        // Insert the string into the set
        if (!unique_dices.insert(dice_str).second) {
            std::cout << "No\n";
            return 0;
        }
    }
    
    std::cout << "Yes\n";
    return 0;
}

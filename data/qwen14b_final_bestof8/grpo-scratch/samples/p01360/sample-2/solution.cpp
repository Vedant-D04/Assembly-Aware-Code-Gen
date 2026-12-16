#include <iostream>
#include <string>

int main() {
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "#") {
            break;
        }
        
        int n = input.size();
        int violations = 0;
        char prev_foot = 'L'; // 'L' for left, 'R' for right
        
        for (int i = 0; i < n; ++i) {
            char current_direction = input[i];
            
            // Determine the foot that should move based on the current direction
            char expected_foot = (prev_foot == 'L') ? 'R' : 'L';
            
            // Check if the current direction requires the same foot as the previous one
            if ((current_direction - '1') % 2 == 0) {
                // Even index means the direction is symmetric (e.g., 2, 4, 6, 8)
                // If the previous foot was L, the next should be R, and vice versa
                if (expected_foot != prev_foot) {
                    violations++;
                }
            } else {
                // Odd index means the direction is asymmetric (e.g., 1, 3, 5, 7, 9)
                // Always switch the foot
                expected_foot = (prev_foot == 'L') ? 'R' : 'L';
                if (expected_foot != prev_foot) {
                    violations++;
                }
            }
            
            // Update the previous foot to the one used this step
            prev_foot = expected_foot;
        }
        
        std::cout << violations << std::endl;
    }
    
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    while (N--) {
        std::vector<int> sides(3);
        std::cin >> sides[0] >> sides[1] >> sides[2];
        
        // Sort the sides to make the largest side last
        std::sort(sides.begin(), sides.end());
        
        // Check the Pythagorean theorem: a^2 + b^2 = c^2
        if (sides[0] * sides[0] + sides[1] * sides[1] == sides[2] * sides[2]) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }
    
    return 0;
}

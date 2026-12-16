#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    
    while (N--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        
        // Sort the sides to simplify the logic
        std::vector<int> sides = {a, b, c};
        std::sort(sides.begin(), sides.end());
        
        // Check the Pythagorean theorem
        if (sides[0] * sides[0] + sides[1] * sides[1] == sides[2] * sides[2]) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }
    
    return 0;
}

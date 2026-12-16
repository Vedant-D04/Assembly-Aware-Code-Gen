#include <iostream>
#include <vector>
#include <algorithm>

bool isRightTriangle(int a, int b, int c) {
    // Sort the sides to ensure the largest side is last
    std::vector<int> sides = {a, b, c};
    std::sort(sides.begin(), sides.end());
    
    // Check the Pythagorean theorem: a^2 + b^2 = c^2
    return (sides[0] * sides[0] + sides[1] * sides[1] == sides[2] * sides[2]);
}

int main() {
    int N;
    std::cin >> N;
    
    while (N--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        
        if (isRightTriangle(a, b, c)) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }
    
    return 0;
}

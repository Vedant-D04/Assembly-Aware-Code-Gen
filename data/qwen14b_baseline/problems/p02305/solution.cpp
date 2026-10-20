#include <iostream>
#include <cmath>

int main() {
    int c1x, c1y, c1r;
    int c2x, c2y, c2r;
    
    std::cin >> c1x >> c1y >> c1r;
    std::cin >> c2x >> c2y >> c2r;
    
    // Calculate the distance between the centers of the two circles
    double distance = std::sqrt(std::pow(c2x - c1x, 2) + std::pow(c2y - c1y, 2));
    
    // Calculate the sum and difference of the radii
    int sum_radii = c1r + c2r;
    int diff_radii = std::abs(c1r - c2r);
    
    if (distance > sum_radii) {
        // The circles do not intersect and there are 4 common tangents
        std::cout << 4 << std::endl;
    } else if (distance == sum_radii) {
        // The circles are externally tangent and there are 3 common tangents
        std::cout << 3 << std::endl;
    } else if (distance > diff_radii) {
        // The circles intersect and there are 2 common tangents
        std::cout << 2 << std::endl;
    } else if (distance == diff_radii) {
        // One circle is internally tangent to the other and there is 1 common tangent
        std::cout << 1 << std::endl;
    } else {
        // One circle is inside the other and there are no common tangents
        std::cout << 0 << std::endl;
    }
    
    return 0;
}

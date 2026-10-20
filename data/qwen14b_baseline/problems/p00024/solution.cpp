#include <iostream>
#include <cmath>

int main() {
    double v;
    while (std::cin >> v) {
        // Calculate the time t required to reach the minimum velocity v
        double t = v / 9.8;
        
        // Calculate the height y the ball falls in time t
        double y = 4.9 * t * t;
        
        // Calculate the floor number
        int floor = std::ceil((y + 5) / 5);
        
        // Output the result
        std::cout << floor << std::endl;
    }
    return 0;
}

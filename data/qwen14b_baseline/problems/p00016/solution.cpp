#include <iostream>
#include <sstream>
#include <cmath>

int main() {
    int x = 0, y = 0;
    double angle = 0.0;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "0,0") break;

        std::stringstream ss(line);
        int d, t;
        char comma;
        ss >> d >> comma >> t;

        // Convert angle to radians
        double radian = t * M_PI / 180.0;

        // Update position
        x += d * cos(radian);
        y += d * sin(radian);
    }

    // Print the integer portion of x and y
    std::cout << static_cast<int>(x) << std::endl;
    std::cout << static_cast<int>(y) << std::endl;

    return 0;
}

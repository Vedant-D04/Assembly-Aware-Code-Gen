#include <iostream>
#include <cmath>

int main() {
    long long x, y;
    std::cin >> x >> y;

    // Calculate the absolute difference between x and y
    long long diff = std::abs(y - x);

    // If x and y have the same sign, the minimum number of presses is the difference
    if ((x > 0 && y > 0) || (x < 0 && y < 0)) {
        std::cout << diff << std::endl;
    } else {
        // If x and y have different signs, we need one additional press to change the sign
        std::cout << diff + 1 << std::endl;
    }

    return 0;
}

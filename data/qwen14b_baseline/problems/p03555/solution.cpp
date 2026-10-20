#include <iostream>
#include <string>

int main() {
    std::string row1, row2;
    std::cin >> row1 >> row2;

    // Check if the grid remains the same when rotated 180 degrees
    if (row1[0] == row2[2] && row1[1] == row2[1] && row1[2] == row2[0]) {
        std::cout << "YES" << std::endl;
    } else {
        std::cout << "NO" << std::endl;
    }

    return 0;
}

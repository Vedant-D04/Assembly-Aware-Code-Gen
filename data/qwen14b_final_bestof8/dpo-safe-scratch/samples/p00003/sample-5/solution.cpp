#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;

    while (N--) {
        std::vector<int> sides(3);
        std::cin >> sides[0] >> sides[1] >> sides[2];

        // Sort the sides to simplify checking for Pythagorean theorem
        std::sort(sides.begin(), sides.end());

        // Check if the sides satisfy the Pythagorean theorem
        if (sides[0] * sides[0] + sides[1] * sides[1] == sides[2] * sides[2]) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }

    return 0;
}

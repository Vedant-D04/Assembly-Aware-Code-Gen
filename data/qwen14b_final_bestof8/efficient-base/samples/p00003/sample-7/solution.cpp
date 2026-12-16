#include <iostream>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    while (N--) {
        int a, b, c;
        std::cin >> a >> b >> c;

        // Sort the sides to ensure c is the largest
        int sides[3] = {a, b, c};
        std::sort(sides, sides + 3);

        // Check the Pythagorean theorem
        if (sides[0] * sides[0] + sides[1] * sides[1] == sides[2] * sides[2]) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }

    return 0;
}

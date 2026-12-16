#include <iostream>

int main() {
    int X, Y;
    std::cin >> X >> Y;

    // Calculate the total cost with the discount
    int total_cost = X + (Y / 2);

    std::cout << total_cost << std::endl;

    return 0;
}

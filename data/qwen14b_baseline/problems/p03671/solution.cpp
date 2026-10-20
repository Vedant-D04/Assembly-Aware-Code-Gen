#include <iostream>
#include <algorithm>

int main() {
    int a, b, c;
    std::cin >> a >> b >> c;

    // Calculate the cost of each possible pair of different bells
    int cost1 = a + b;
    int cost2 = a + c;
    int cost3 = b + c;

    // Find the minimum cost
    int min_cost = std::min({cost1, cost2, cost3});

    // Output the minimum cost
    std::cout << min_cost << std::endl;

    return 0;
}

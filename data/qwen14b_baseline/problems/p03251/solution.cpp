#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, M, X, Y;
    std::cin >> N >> M >> X >> Y;

    std::vector<int> x_cities(N);
    std::vector<int> y_cities(M);

    for (int i = 0; i < N; ++i) {
        std::cin >> x_cities[i];
    }

    for (int i = 0; i < M; ++i) {
        std::cin >> y_cities[i];
    }

    // Find the maximum city in Empire A's list that is less than X
    int max_x_less_than_X = *std::max_element(x_cities.begin(), x_cities.end());
    if (max_x_less_than_X >= X) {
        std::cout << "War" << std::endl;
        return 0;
    }

    // Find the minimum city in Empire B's list that is greater than or equal to Y
    int min_y_greater_or_equal_Y = *std::min_element(y_cities.begin(), y_cities.end());
    if (min_y_greater_or_equal_Y <= Y) {
        std::cout << "War" << std::endl;
        return 0;
    }

    // Check if there exists a Z such that X < Z <= Y and all conditions are satisfied
    if (max_x_less_than_X < X && min_y_greater_or_equal_Y > Y) {
        std::cout << "No War" << std::endl;
    } else {
        std::cout << "War" << std::endl;
    }

    return 0;
}

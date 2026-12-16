#include <iostream>
#include <vector>

int main() {
    int a, b, c, d, e, k;
    std::cin >> a >> b >> c >> d >> e >> k;

    // Calculate the distances between each pair of antennas
    std::vector<int> distances;
    for (int i = 0; i < 5; ++i) {
        for (int j = i + 1; j < 5; ++j) {
            distances.push_back(std::abs(e[i] - e[j]));
        }
    }

    // Check if any distance is greater than k
    for (int dist : distances) {
        if (dist > k) {
            std::cout << ":(" << std::endl;
            return 0;
        }
    }

    std::cout << "Yay!" << std::endl;
    return 0;
}

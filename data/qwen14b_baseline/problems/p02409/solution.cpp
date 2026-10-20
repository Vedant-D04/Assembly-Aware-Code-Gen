#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    // Initialize a 4x3x10 array to store the number of tenants in each room
    std::vector<std::vector<std::vector<int>>> buildings(4, std::vector<std::vector<int>>(3, std::vector<int>(10, 0)));

    // Process each notice
    for (int i = 0; i < n; ++i) {
        int b, f, r, v;
        std::cin >> b >> f >> r >> v;
        buildings[b-1][f-1][r-1] += v;
    }

    // Output the number of tenants for each room in each building
    for (int b = 0; b < 4; ++b) {
        for (int f = 0; f < 3; ++f) {
            for (int r = 0; r < 10; ++r) {
                std::cout << " " << buildings[b][f][r];
            }
            std::cout << std::endl;
        }
        if (b < 3) {
            std::cout << "####################" << std::endl;
        }
    }

    return 0;
}

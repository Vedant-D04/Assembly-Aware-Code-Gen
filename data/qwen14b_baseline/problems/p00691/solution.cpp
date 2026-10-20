#include <iostream>
#include <cmath>

int main() {
    int z;
    while (std::cin >> z) {
        if (z == 0) break;
        
        long long z_cubed = static_cast<long long>(z) * z * z;
        long long max_sum = 0;
        
        for (int x = 1; x <= z; ++x) {
            for (int y = x; y <= z; ++y) {
                long long sum_of_cubes = static_cast<long long>(x) * x * x + static_cast<long long>(y) * y * y;
                if (sum_of_cubes > z_cubed) break;
                if (sum_of_cubes > max_sum) {
                    max_sum = sum_of_cubes;
                }
            }
        }
        
        std::cout << z_cubed - max_sum << std::endl;
    }
    
    return 0;
}

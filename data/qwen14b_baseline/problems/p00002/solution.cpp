#include <iostream>
#include <cmath>

int main() {
    long long a, b;
    while (std::cin >> a >> b) {
        long long sum = a + b;
        int digit_count = static_cast<int>(std::log10(sum)) + 1;
        std::cout << digit_count << std::endl;
    }
    return 0;
}

#include <iostream>
#include <cmath>

int main() {
    long long X, Y;
    std::cin >> X >> Y;

    long long max_length = 0;
    for (long long i = X; i <= Y; ++i) {
        long long current_length = 1;
        long long next_value = i * 2;
        while (next_value <= Y) {
            ++current_length;
            next_value *= 2;
        }
        max_length = std::max(max_length, current_length);
    }

    std::cout << max_length << std::endl;
    return 0;
}

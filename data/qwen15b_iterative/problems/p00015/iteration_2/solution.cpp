#include <iostream>
#include <limits>

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        long long a, b;
        std::cin >> a >> b;

        // Check if the sum exceeds the maximum value of an int
        if (a > INT_MAX - b || b > INT_MAX - a) {
            std::cout << "overflow" << std::endl;
        } else {
            std::cout << a + b << std::endl;
        }
    }

    return 0;
}

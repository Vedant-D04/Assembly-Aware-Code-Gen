#include <iostream>
#include <limits>

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        long long a, b;
        std::cin >> a >> b;

        if (a > std::numeric_limits<long long>::max() - b || b > std::numeric_limits<long long>::max() - a) {
            std::cout << "overflow" << std::endl;
        } else {
            std::cout << a + b << std::endl;
        }
    }

    return 0;
}

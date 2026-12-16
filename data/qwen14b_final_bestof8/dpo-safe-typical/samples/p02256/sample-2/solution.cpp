#include <iostream>
#include <numeric> // For std::gcd

int main() {
    int a, b;
    std::cin >> a >> b;
    std::cout << std::gcd(a, b) << '\n';
    return 0;
}

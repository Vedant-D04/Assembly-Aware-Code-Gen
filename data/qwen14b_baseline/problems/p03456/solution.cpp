#include <iostream>
#include <cmath>
#include <string>

int main() {
    int a, b;
    std::cin >> a >> b;

    // Concatenate a and b
    std::string concatenated = std::to_string(a) + std::to_string(b);
    long long concatenatedNumber = std::stoll(concatenated);

    // Check if the concatenated number is a perfect square
    long long root = static_cast<long long>(std::sqrt(concatenatedNumber));
    if (root * root == concatenatedNumber) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}

#include <iostream>
#include <string>

int main() {
    std::string N;
    std::cin >> N;

    int sum = 0;
    for (char digit : N) {
        sum += digit - '0';
    }

    if (sum % 9 == 0) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}

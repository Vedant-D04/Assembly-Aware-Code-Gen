#include <iostream>

int main() {
    int n;
    std::cin >> n;

    // Check if the number has three or more consecutive same digits
    if (n >= 1000 && n <= 9999) {
        bool found = false;
        for (int i = 0; i < 3; ++i) {
            if ((n / (int)(pow(10, i + 1))) % 10 == (n / (int)(pow(10, i))) % 10) {
                found = true;
                break;
            }
        }

        if (found) {
            std::cout << "Yes" << std::endl;
        } else {
            std::cout << "No" << std::endl;
        }
    } else {
        std::cout << "Invalid input" << std::endl;
    }

    return 0;
}

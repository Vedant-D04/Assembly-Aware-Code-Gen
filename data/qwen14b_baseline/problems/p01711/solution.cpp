#include <iostream>
#include <string>
#include <vector>

bool isIdempotent(const std::string& filter) {
    // Apply the filter once
    std::string firstApplication = filter;
    for (int i = 0; i < 128; ++i) {
        int neighborBits = (filter[i] << 6) | (filter[(i + 1) % 128] << 5) |
                          (filter[(i + 2) % 128] << 4) | (filter[(i + 3) % 128] << 3) |
                          (filter[(i + 4) % 128] << 2) | (filter[(i + 5) % 128] << 1) |
                          filter[(i + 6) % 128];
        firstApplication[i] = filter[neighborBits];
    }

    // Apply the filter again
    std::string secondApplication = firstApplication;
    for (int i = 0; i < 128; ++i) {
        int neighborBits = (firstApplication[i] << 6) | (firstApplication[(i + 1) % 128] << 5) |
                          (firstApplication[(i + 2) % 128] << 4) | (firstApplication[(i + 3) % 128] << 3) |
                          (firstApplication[(i + 4) % 128] << 2) | (firstApplication[(i + 5) % 128] << 1) |
                          firstApplication[(i + 6) % 128];
        secondApplication[i] = filter[neighborBits];
    }

    // Check if the second application is the same as the first
    return firstApplication == secondApplication;
}

int main() {
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "#") break;
        if (isIdempotent(input)) {
            std::cout << "yes\n";
        } else {
            std::cout << "no\n";
        }
    }
    return 0;
}

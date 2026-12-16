#include <iostream>

int main() {
    int M;
    std::cin >> M;

    // Calculate the number of hours until New Year at M o'clock on 30th, December
    int hours_until_new_year = 24 - M + 30 * 24;

    // Print the result
    std::cout << hours_until_new_year << std::endl;

    return 0;
}

#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    // Extract month and day from the date string
    int month = std::stoi(S.substr(5, 2));
    int day = std::stoi(S.substr(8, 2));

    // Check if the date is not later than April 30, 2019
    if (month <= 4 || (month == 4 && day <= 30)) {
        std::cout << "Heisei" << std::endl;
    } else {
        std::cout << "TBD" << std::endl;
    }

    return 0;
}

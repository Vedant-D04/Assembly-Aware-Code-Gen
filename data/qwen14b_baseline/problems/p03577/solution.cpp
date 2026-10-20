#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    // The length of "FESTIVAL" is 8
    const int FESTIVAL_LENGTH = 8;

    // Remove "FESTIVAL" from the end of the string
    std::string festivalName = S.substr(0, S.length() - FESTIVAL_LENGTH);

    // Output the result
    std::cout << "Rng is going to a festival of " << festivalName << std::endl;

    return 0;
}

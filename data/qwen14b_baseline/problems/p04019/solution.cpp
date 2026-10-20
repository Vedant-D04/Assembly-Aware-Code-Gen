#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    int north = 0, south = 0, east = 0, west = 0;

    for (char c : S) {
        if (c == 'N') north++;
        else if (c == 'S') south++;
        else if (c == 'E') east++;
        else if (c == 'W') west++;
    }

    if (north == south && east == west) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}

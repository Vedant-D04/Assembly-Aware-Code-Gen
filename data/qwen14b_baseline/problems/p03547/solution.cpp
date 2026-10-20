#include <iostream>
#include <string>

int main() {
    char X, Y;
    std::cin >> X >> Y;

    // Convert hexadecimal characters to their integer values
    int valueX, valueY;
    if (X >= 'A' && X <= 'F') {
        valueX = X - 'A' + 10;
    } else {
        valueX = X - '0';
    }

    if (Y >= 'A' && Y <= 'F') {
        valueY = Y - 'A' + 10;
    } else {
        valueY = Y - '0';
    }

    // Compare the values and print the appropriate symbol
    if (valueX < valueY) {
        std::cout << "<";
    } else if (valueX > valueY) {
        std::cout << ">";
    } else {
        std::cout << "=";
    }

    return 0;
}

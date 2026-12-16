#include <iostream>

int main() {
    int X, Y;
    std::cin >> X >> Y;

    // Check if Y is even
    if (Y % 2 != 0) {
        std::cerr << "Error: Y must be an even number." << std::endl;
        return 1;
    }

    // Calculate the discounted fare for the bus trip
    int discountedBusFare = Y / 2;

    // Calculate the total fare for the round trip
    int totalFare = X + discountedBusFare;

    // Print the total fare
    std::cout << totalFare << std::endl;

    return 0;
}

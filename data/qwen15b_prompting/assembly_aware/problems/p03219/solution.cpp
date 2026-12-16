#include <iostream>

int main() {
    int X, Y;
    std::cin >> X >> Y;

    // Calculate the discounted fare for the bus trip
    int discountedBusFare = Y / 2;

    // Calculate the total fare for the round trip using the ticket
    int totalFareWithTicket = X + discountedBusFare;

    // Print the total fare
    std::cout << totalFareWithTicket << std::endl;

    return 0;
}

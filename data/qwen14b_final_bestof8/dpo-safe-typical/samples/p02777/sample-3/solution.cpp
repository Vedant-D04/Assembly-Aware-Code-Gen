#include <iostream>
#include <string>

int main() {
    std::string S, T, U;
    int A, B;

    std::cin >> S >> T >> A >> B >> U;

    // Compute the decrement based on whether U matches S or T
    int decrement = (U == S) ? 1 : 0;

    // Output the new counts
    std::cout << A - decrement << " " << B - (1 - decrement) << std::endl;

    return 0;
}

#include <iostream>
#include <string>

int main() {
    std::string S, T, U;
    int A, B;

    // Read input
    std::cin >> S >> T;
    std::cin >> A >> B;
    std::cin >> U;

    // Check which type of ball was thrown away and adjust counts accordingly
    if (S == U) {
        A--;
    } else if (T == U) {
        B--;
    }

    // Output the result
    std::cout << A << " " << B << std::endl;

    return 0;
}

#include <iostream>
#include <string>

int main() {
    std::string S, T, U;
    int A, B;

    // Read input
    std::cin >> S >> T >> A >> B >> U;

    // Check which ball was thrown away and adjust the counts
    if (U == S) {
        A--;
    } else if (U == T) {
        B--;
    }

    // Output the result
    std::cout << A << " " << B << std::endl;

    return 0;
}

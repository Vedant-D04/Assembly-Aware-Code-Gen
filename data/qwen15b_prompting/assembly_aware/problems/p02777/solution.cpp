#include <iostream>
#include <string>

int main() {
    std::string S, T;
    int A, B, U;

    // Read input
    std::cin >> S >> T >> A >> B >> U;

    // Calculate the number of balls with S and T after throwing away the ball with U
    int remaining_S = A - (U == S);
    int remaining_T = B - (U == T);

    // Print the result
    std::cout << remaining_S << " " << remaining_T << std::endl;

    return 0;
}

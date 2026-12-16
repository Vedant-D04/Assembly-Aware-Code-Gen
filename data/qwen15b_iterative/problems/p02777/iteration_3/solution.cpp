#include <iostream>
#include <string>

int main() {
    std::string S, T;
    int A, B, U;
    
    // Read input
    std::cin >> S >> T >> A >> B >> U;
    
    // Calculate the new counts
    int new_A = A - (S == U);
    int new_B = B - (T == U);
    
    // Print the result
    std::cout << new_A << " " << new_B << std::endl;
    
    return 0;
}

#include <iostream>
#include <string>

int main() {
    char S[11], T[11], U[11];
    int A, B;
    
    // Read input
    std::cin >> S >> T >> A >> B >> U;
    
    // Compare and update counts
    if (S == U) {
        std::cout << A - 1 << " " << B << "\n";
    } else {
        std::cout << A << " " << B - 1 << "\n";
    }
    
    return 0;
}

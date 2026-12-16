#include <iostream>
#include <string>

int main() {
    std::string S, T, U;
    int A, B;
    
    std::cin >> S >> T;
    std::cin >> A >> B;
    std::cin >> U;
    
    if (U == S) {
        std::cout << A - 1 << " " << B << '\n';
    } else {
        std::cout << A << " " << B - 1 << '\n';
    }
    
    return 0;
}

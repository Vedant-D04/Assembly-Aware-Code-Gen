#include <iostream>
#include <string>

int main() {
    std::string S, T, U;
    int A, B;
    
    std::cin >> S >> T >> A >> B >> U;
    
    if (S.compare(U) == 0) {
        std::cout << A - 1 << " " << B << '\n';
    } else {
        std::cout << A << " " << B - 1 << '\n';
    }
    
    return 0;
}

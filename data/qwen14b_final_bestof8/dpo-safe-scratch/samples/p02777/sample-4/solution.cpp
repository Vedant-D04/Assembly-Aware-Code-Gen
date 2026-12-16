#include <iostream>
#include <string>

int main() {
    std::string S, T, U;
    int A, B;
    
    std::cin >> S >> T;
    std::cin >> A >> B;
    std::cin >> U;
    
    if (U == S) {
        A--;
    } else if (U == T) {
        B--;
    }
    
    std::cout << A << " " << B << std::endl;
    
    return 0;
}

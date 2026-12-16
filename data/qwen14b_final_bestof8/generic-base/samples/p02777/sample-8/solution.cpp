#include <iostream>
#include <string>

int main() {
    std::string S, T, U;
    int A, B;
    std::cin >> S >> T >> A >> B >> U;
    
    if (U == S) A--;
    else if (U == T) B--;
    
    std::cout << A << " " << B;
    return 0;
}

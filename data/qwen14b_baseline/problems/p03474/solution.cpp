#include <iostream>
#include <string>
#include <cctype>

int main() {
    int A, B;
    std::cin >> A >> B;
    
    std::string S;
    std::cin >> S;
    
    // Check the length of the string
    if (S.length() != A + B + 1) {
        std::cout << "No" << std::endl;
        return 0;
    }
    
    // Check the (A+1)-th character
    if (S[A] != '-') {
        std::cout << "No" << std::endl;
        return 0;
    }
    
    // Check the other characters
    for (size_t i = 0; i < S.length(); ++i) {
        if (i != A && !std::isdigit(S[i])) {
            std::cout << "No" << std::endl;
            return 0;
        }
    }
    
    std::cout << "Yes" << std::endl;
    return 0;
}

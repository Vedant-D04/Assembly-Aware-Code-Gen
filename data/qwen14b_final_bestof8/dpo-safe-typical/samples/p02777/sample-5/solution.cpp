#include <iostream>

int main() {
    char S[11], T[11], U[11];
    int A, B;
    
    std::cin >> S >> T;
    std::cin >> A >> B;
    std::cin >> U;
    
    bool matchS = true;
    bool matchT = true;
    
    // Compare U with S
    for (int i = 0; S[i] != '\0'; ++i) {
        if (U[i] != S[i]) {
            matchS = false;
            break;
        }
    }
    
    // Compare U with T
    for (int i = 0; T[i] != '\0'; ++i) {
        if (U[i] != T[i]) {
            matchT = false;
            break;
        }
    }
    
    if (matchS) {
        --A;
    } else if (matchT) {
        --B;
    }
    
    std::cout << A << " " << B << std::endl;
    
    return 0;
}

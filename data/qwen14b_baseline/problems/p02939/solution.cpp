#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;
    
    int K = 1; // Start with at least one partition
    for (size_t i = 1; i < S.size(); ++i) {
        if (S[i] != S[i - 1]) {
            ++K;
        }
    }
    
    std::cout << K << std::endl;
    return 0;
}

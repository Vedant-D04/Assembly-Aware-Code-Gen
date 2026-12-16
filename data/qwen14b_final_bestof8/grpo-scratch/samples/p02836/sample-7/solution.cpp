#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;
    
    int n = S.length();
    int hugs = 0;
    
    for (int i = 0; i < n / 2; ++i) {
        if (S[i] != S[n - i - 1]) {
            ++hugs;
        }
    }
    
    std::cout << hugs << std::endl;
    
    return 0;
}

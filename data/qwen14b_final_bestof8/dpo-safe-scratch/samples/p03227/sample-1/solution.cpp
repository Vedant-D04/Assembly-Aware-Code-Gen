#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;
    
    if (S.length() == 3) {
        std::reverse(S.begin(), S.end());
    }
    
    std::cout << S << std::endl;
    
    return 0;
}

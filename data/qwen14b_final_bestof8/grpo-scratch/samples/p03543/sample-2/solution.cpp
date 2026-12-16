#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    
    std::string numStr = std::to_string(N);
    
    for (size_t i = 0; i <= numStr.length() - 3; ++i) {
        if (numStr[i] == numStr[i + 1] && numStr[i] == numStr[i + 2]) {
            std::cout << "Yes" << std::endl;
            return 0;
        }
    }
    
    std::cout << "No" << std::endl;
    return 0;
}

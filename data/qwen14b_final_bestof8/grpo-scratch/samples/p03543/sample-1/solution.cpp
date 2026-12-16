#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    
    // Convert the integer to a string to easily check consecutive digits
    std::string strN = std::to_string(N);
    
    // Check for three or more consecutive same digits
    if (strN[0] == strN[1] && strN[1] == strN[2]) {
        std::cout << "Yes" << std::endl;
    } else if (strN[1] == strN[2] && strN[2] == strN[3]) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }
    
    return 0;
}

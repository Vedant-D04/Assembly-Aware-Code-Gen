#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;
    
    // Replace the first four characters with "2018"
    S.replace(0, 4, "2018");
    
    std::cout << S << std::endl;
    
    return 0;
}

#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;
    
    for (char& c : S) {
        c = 'x';
    }
    
    std::cout << S << std::endl;
    
    return 0;
}

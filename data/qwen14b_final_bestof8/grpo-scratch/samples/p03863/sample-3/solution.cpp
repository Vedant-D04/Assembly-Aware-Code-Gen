#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    
    int n = s.size();
    
    // If the length of the string is odd, Takahashi wins.
    // If the length of the string is even, Aoki wins.
    if (n % 2 == 1) {
        std::cout << "First\n";
    } else {
        std::cout << "Second\n";
    }
    
    return 0;
}

#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s;
    std::cin >> s;
    
    int n = s.size();
    int hugs = 0;
    
    for (int i = 0; i < n / 2; ++i) {
        if (s[i] != s[n - i - 1]) {
            ++hugs;
        }
    }
    
    std::cout << hugs << std::endl;
    
    return 0;
}

#include <iostream>
#include <string>

bool isPatternInRing(const std::string& s, const std::string& p) {
    int n = s.length();
    int m = p.length();
    
    // Concatenate the string with itself to simulate the ring
    std::string doubled_s = s + s;
    
    // Check if the pattern exists in the doubled string
    for (int i = 0; i < n; ++i) {
        bool match = true;
        for (int j = 0; j < m; ++j) {
            if (doubled_s[i + j] != p[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            return true;
        }
    }
    return false;
}

int main() {
    std::string s, p;
    std::cin >> s >> p;
    
    if (isPatternInRing(s, p)) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }
    
    return 0;
}

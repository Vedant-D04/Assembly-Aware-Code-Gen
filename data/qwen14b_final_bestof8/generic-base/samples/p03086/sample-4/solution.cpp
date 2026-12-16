#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s;
    std::cin >> s;
    
    int max_len = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        for (size_t j = i; j <= s.size(); ++j) {
            bool valid = true;
            for (size_t k = i; k < j; ++k) {
                if (s[k] != 'A' && s[k] != 'C' && s[k] != 'G' && s[k] != 'T') {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                max_len = std::max(max_len, static_cast<int>(j - i));
            }
        }
    }
    
    std::cout << max_len << std::endl;
    return 0;
}

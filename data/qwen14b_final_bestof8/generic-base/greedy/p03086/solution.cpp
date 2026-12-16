#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s;
    std::cin >> s;
    
    int max_len = 0;
    for (int i = 0; i < s.size(); ++i) {
        int len = 0;
        for (int j = i; j < s.size(); ++j) {
            if (s[j] == 'A' || s[j] == 'C' || s[j] == 'G' || s[j] == 'T') {
                ++len;
            } else {
                break;
            }
            max_len = std::max(max_len, len);
        }
    }
    
    std::cout << max_len << std::endl;
    return 0;
}

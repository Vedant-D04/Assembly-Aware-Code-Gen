#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.size();
    int max_len = 0;

    for (int i = 0; i < n; ++i) {
        int len = 0;
        for (int j = i; j < n; ++j) {
            if (s[j] == 'A' || s[j] == 'C' || s[j] == 'G' || s[j] == 'T') {
                ++len;
            } else {
                break;
            }
            if (len > max_len) {
                max_len = len;
            }
        }
    }

    std::cout << max_len << std::endl;
    return 0;
}

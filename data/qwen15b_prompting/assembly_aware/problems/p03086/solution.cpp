#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int max_length = 0;
    for (size_t i = 0; i < s.length(); ++i) {
        if (s[i] == 'A' || s[i] == 'C' || s[i] == 'G' || s[i] == 'T') {
            size_t j = i;
            while (j < s.length() && (s[j] == 'A' || s[j] == 'C' || s[j] == 'G' || s[j] == 'T')) {
                ++j;
            }
            max_length = std::max(max_length, j - i);
        }
    }

    std::cout << max_length << std::endl;

    return 0;
}

#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s;
    std::cin >> s;

    int max_length = 0;
    for (size_t i = 0; i < s.length(); ++i) {
        for (size_t j = i + 1; j <= s.length(); ++j) {
            std::string sub = s.substr(i, j - i);
            if (std::all_of(sub.begin(), sub.end(), [](char c){return c == 'A' || c == 'C' || c == 'G' || c == 'T';})) {
                max_length = std::max(max_length, static_cast<int>(sub.length()));
            }
        }
    }

    std::cout << max_length << std::endl;

    return 0;
}

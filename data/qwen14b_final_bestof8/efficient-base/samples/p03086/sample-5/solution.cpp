#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string S;
    std::cin >> S;

    int max_length = 0;
    int current_length = 0;

    for (char c : S) {
        if (c == 'A' || c == 'C' || c == 'G' || c == 'T') {
            current_length++;
        } else {
            max_length = std::max(max_length, current_length);
            current_length = 0;
        }
    }

    max_length = std::max(max_length, current_length);

    std::cout << max_length << '\n';

    return 0;
}

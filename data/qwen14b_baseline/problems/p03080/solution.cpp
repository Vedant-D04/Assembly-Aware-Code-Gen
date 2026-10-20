#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    std::string s;
    std::cin >> s;

    int red_count = 0;
    int blue_count = 0;

    for (char c : s) {
        if (c == 'R') {
            red_count++;
        } else if (c == 'B') {
            blue_count++;
        }
    }

    if (red_count > blue_count) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}

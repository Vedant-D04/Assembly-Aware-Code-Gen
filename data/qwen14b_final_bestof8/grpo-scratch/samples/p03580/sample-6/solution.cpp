#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    std::string s;
    std::cin >> s;

    int operations = 0;
    for (int i = 0; i <= N - 3; ++i) {
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            operations++;
            // Remove tokens from X and Z, and place a new token on Y
            s[i] = '0';
            s[i + 2] = '0';
            s[i + 1] = '1';
        }
    }

    std::cout << operations << std::endl;
    return 0;
}

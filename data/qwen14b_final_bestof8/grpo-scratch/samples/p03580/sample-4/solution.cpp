#include <iostream>
#include <string>

int main() {
    int N;
    std::string s;
    std::cin >> N >> s;

    int count = 0;
    for (int i = 0; i <= N - 3; ++i) {
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            ++count;
            // Mark the cells as used by setting them to '0'
            s[i] = '0';
            s[i + 2] = '0';
            s[i + 1] = '1';
        }
    }

    std::cout << count << std::endl;
    return 0;
}

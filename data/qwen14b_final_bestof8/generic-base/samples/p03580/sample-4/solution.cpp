#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    std::string s;
    std::cin >> s;

    int count = 0;
    for (int i = 0; i < N - 2; ++i) {
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            ++count;
            s[i] = '0';
            s[i + 2] = '0';
        }
    }

    std::cout << count << std::endl;
    return 0;
}

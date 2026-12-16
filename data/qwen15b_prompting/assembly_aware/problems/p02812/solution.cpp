#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;

    int count = 0;
    for (int i = 0; i <= n - 3; ++i) {
        if (s[i] == 'A' && s[i + 1] == 'B' && s[i + 2] == 'C') {
            ++count;
        }
    }

    std::cout << count << std::endl;

    return 0;
}

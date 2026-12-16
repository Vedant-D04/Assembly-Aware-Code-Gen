#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s;
    std::cin >> s;
    int n = s.size();
    int changes = 0;
    for (int i = 0; i < n / 2; ++i) {
        if (s[i] != s[n - i - 1]) {
            ++changes;
        }
    }
    std::cout << changes << std::endl;
    return 0;
}

#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;

    int n = s.size();
    int hugs = 0;

    for (int i = 0; i < n / 2; ++i) {
        if (s[i] != s[n - i - 1]) {
            ++hugs;
        }
    }

    std::cout << hugs << '\n';

    return 0;
}

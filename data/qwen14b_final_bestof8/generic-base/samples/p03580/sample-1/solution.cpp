#include <iostream>
#include <string>

int main() {
    int N;
    std::string s;
    std::cin >> N >> s;

    int ans = 0;
    for (int i = 0; i <= N - 3; ++i) {
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            ++ans;
            s[i] = '0';
            s[i + 2] = '0';
        }
    }

    std::cout << ans << std::endl;
    return 0;
}

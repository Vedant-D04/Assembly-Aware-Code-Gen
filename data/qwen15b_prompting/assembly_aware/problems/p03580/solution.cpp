#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;

    std::vector<int> tokens(n);
    for (int i = 0; i < n; ++i) {
        tokens[i] = s[i] == '1';
    }

    int ans = 0;
    for (int i = 0; i + 2 < n; ++i) {
        if (tokens[i] && tokens[i + 2]) {
            ans++;
            tokens[i] = false;
            tokens[i + 2] = true;
        }
    }

    std::cout << ans << std::endl;

    return 0;
}

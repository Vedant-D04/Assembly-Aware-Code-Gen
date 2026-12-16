#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;
    
    int ans = 0;
    for(int i = 0; i < n - 2; ++i) {
        if(s[i] == 'A' && s[i + 1] == 'B' && s[i + 2] == 'C') {
            ++ans;
        }
    }
    std::cout << ans << '\n';
    return 0;
}

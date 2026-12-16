#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    long long ans = 0;
    long long tmplength = 0;
    
    for (long long i = 0; i < s.size(); ++i) {
        if (s[i] != 'A' && s[i] != 'C' && s[i] != 'G' && s[i] != 'T') {
            if (tmplength > ans) {
                ans = tmplength;
            }
            tmplength = 0;
        } else {
            ++tmplength;
        }
    }
    
    if (tmplength > ans) {
        ans = tmplength;
    }
    
    std::cout << ans << '\n';
    return 0;
}

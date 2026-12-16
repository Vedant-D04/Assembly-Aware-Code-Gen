#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    
    int n;
    std::string s;
    std::cin >> n >> s;
    
    for (int si = 0; si < 2; ++si) {
        for (int ti = 0; ti < 2; ++ti) {
            std::vector<int> d(n);
            d[0] = si;
            d[1] = ti;
            for (int i = 0; i < n; ++i) {
                int ni = (i + 1) % n;
                int nni = (i + 2) % n;
                d[nni] = d[i] ^ d[ni] ^ (s[ni] == 'x');
            }
            if (d[0] == si && d[1] == ti) {
                for (int i = 0; i < n; ++i) {
                    std::cout << "SW"[d[i]];
                }
                std::cout << '\n';
                return 0;
            }
        }
    }
    std::cout << -1 << '\n';
}

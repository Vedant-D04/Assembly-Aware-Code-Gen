#include <iostream>
#include <string>
#include <unordered_map>

int digitValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    return c - 'A' + 10;
}

int main() {
    std::unordered_map<int, int> cache;
    auto trailingZeros = [&](int n, const std::string& m) -> int {
        if (cache.count(n)) return cache[n];
        
        int result = 0;
        for (char c : m) result += digitValue(c);
        
        int cnt = 0;
        while (result > 0) {
            if (result % n == 0) ++cnt;
            else break;
            result /= n;
        }
        
        return cache[n] = cnt;
    };

    int n;
    std::string m;
    while (std::cin >> n >> m && !(n == 0 && m == "0")) {
        std::cout << trailingZeros(n, m) << std::endl;
    }

    return 0;
}

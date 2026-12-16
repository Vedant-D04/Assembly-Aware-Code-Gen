#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

int convert_to_base_10(const std::string& s, int base) {
    int result = 0;
    for (char c : s) {
        result *= base;
        result += std::isdigit(c) ? c - '0' : c - 'A' + 10;
    }
    return result;
}

int count_trailing_zeros(int n, int m) {
    int count = 0;
    for (int i = n; i <= m; i *= n) {
        count += m / i;
    }
    return count;
}

int main() {
    int n, m;
    std::string m_str;
    while (std::cin >> n >> m_str && !(n == 0 && m_str == "0")) {
        m = convert_to_base_10(m_str, n);
        std::cout << count_trailing_zeros(n, m) << std::endl;
    }
    return 0;
}

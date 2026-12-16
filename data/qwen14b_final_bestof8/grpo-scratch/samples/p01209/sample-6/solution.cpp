#include <iostream>
#include <string>
#include <cmath>

int main() {
    std::string n_str, m_str;
    while (std::cin >> n_str >> m_str) {
        if (n_str == "0" && m_str == "0") break;
        
        int n = std::stoi(n_str);
        long long m = 0;
        for (char c : m_str) {
            if (c >= '0' && c <= '9') {
                m = m * n + (c - '0');
            } else {
                m = m * n + (c - 'A' + 10);
            }
        }

        int count = 0;
        for (long long i = n; m / i > 0; i *= n) {
            count += m / i;
        }

        std::cout << count << std::endl;
    }
    return 0;
}

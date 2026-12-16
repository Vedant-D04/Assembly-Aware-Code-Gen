#include <iostream>
#include <string>
#include <cmath>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "0 0") break;
        
        int N = 0;
        size_t pos = 0;
        while (pos < line.size() && line[pos] != ' ') {
            N = N * 10 + (line[pos] - '0');
            ++pos;
        }
        ++pos; // skip the space
        
        std::string M_str = line.substr(pos);
        long long M = 0;
        for (char c : M_str) {
            if (c >= '0' && c <= '9') {
                M = M * N + (c - '0');
            } else {
                M = M * N + (c - 'A' + 10);
            }
        }
        
        int count = 0;
        for (long long i = N; M / i > 0; i *= N) {
            count += M / i;
        }
        
        std::cout << count << std::endl;
    }
    return 0;
}

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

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
        
        std::string M = line.substr(pos);
        
        long long num = 0;
        for (char c : M) {
            if (c >= '0' && c <= '9') {
                num = num * N + (c - '0');
            } else {
                num = num * N + (c - 'A' + 10);
            }
        }
        
        int trailingZeros = 0;
        for (int i = N; i <= num; i *= N) {
            trailingZeros += num / i;
        }
        
        std::cout << trailingZeros << std::endl;
    }
    return 0;
}

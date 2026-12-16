#include <iostream>
#include <string>
#include <vector>
#include <cmath>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "0 0") break;
        
        int base = 0, pos = 0;
        while (line[pos] != ' ') base = base * 10 + (line[pos++] - '0');
        
        unsigned long long num = 0;
        while (pos < line.size()) {
            char ch = line[pos++];
            int digit = (ch >= 'A') ? ch - 'A' + 10 : ch - '0';
            num = num * base + digit;
        }
        
        int trailingZeros = 0;
        for (unsigned long long i = base; i <= num; i *= base) {
            for (unsigned long long j = i; j > 0; j /= base) {
                if (j % base == 0) trailingZeros++;
            }
        }
        
        std::cout << trailingZeros << std::endl;
    }
    return 0;
}

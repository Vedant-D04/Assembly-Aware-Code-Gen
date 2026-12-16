#include <iostream>
#include <string>
#include <vector>
#include <cmath>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "0 0") break;
        int N;
        std::string M;
        std::istringstream iss(line);
        iss >> N >> M;

        // Convert M from base N to decimal
        long long decimalM = 0;
        for (char c : M) {
            if (c >= '0' && c <= '9') decimalM = decimalM * N + (c - '0');
            else decimalM = decimalM * N + (c - 'A' + 10);
        }

        // Count trailing zeros in M! in base N
        int trailingZeros = 0;
        for (long long i = N; decimalM / i >= 1; i *= N) {
            trailingZeros += decimalM / i;
        }

        std::cout << trailingZeros << std::endl;
    }
    return 0;
}

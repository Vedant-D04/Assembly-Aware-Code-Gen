#include <iostream>
#include <string>
#include <vector>
#include <cmath>

int convertToDecimal(const std::string& num, int base) {
    int decimal = 0;
    for (char ch : num) {
        if (ch >= '0' && ch <= '9') {
            decimal = decimal * base + (ch - '0');
        } else {
            decimal = decimal * base + (ch - 'A' + 10);
        }
    }
    return decimal;
}

int countTrailingZeros(int n, int m) {
    int count = 0;
    for (int i = n; i <= m; i *= n) {
        count += m / i;
    }
    return count;
}

int main() {
    int n, m;
    std::string mStr;
    while (std::cin >> n >> mStr) {
        if (n == 0 && mStr == "0") break;
        m = convertToDecimal(mStr, n);
        std::cout << countTrailingZeros(n, m) << std::endl;
    }
    return 0;
}

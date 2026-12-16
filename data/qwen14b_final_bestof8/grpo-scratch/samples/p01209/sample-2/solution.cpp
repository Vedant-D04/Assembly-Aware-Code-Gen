#include <iostream>
#include <string>
#include <cmath>

int convertToDecimal(const std::string& str, int base) {
    int result = 0;
    for (char ch : str) {
        if ('0' <= ch && ch <= '9') {
            result = result * base + (ch - '0');
        } else {
            result = result * base + (ch - 'A' + 10);
        }
    }
    return result;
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
        if (n == 0 && mStr == "0") {
            break;
        }
        m = convertToDecimal(mStr, n);
        std::cout << countTrailingZeros(n, m) << std::endl;
    }
    return 0;
}

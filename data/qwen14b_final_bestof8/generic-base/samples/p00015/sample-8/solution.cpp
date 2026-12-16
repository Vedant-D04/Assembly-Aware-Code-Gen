#include <iostream>
#include <string>
#include <algorithm>

std::string addLargeNumbers(const std::string& a, const std::string& b) {
    std::string result;
    int carry = 0;
    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry > 0) {
        int digitA = (i >= 0) ? a[i] - '0' : 0;
        int digitB = (j >= 0) ? b[j] - '0' : 0;
        int sum = digitA + digitB + carry;
        carry = sum / 10;
        result.push_back((sum % 10) + '0');
        i--;
        j--;
    }

    std::reverse(result.begin(), result.end());
    return result;
}

int main() {
    int N;
    std::cin >> N;
    std::string a, b;

    while (N--) {
        std::cin >> a >> b;
        std::string sum = addLargeNumbers(a, b);
        if (sum.size() > 80) {
            std::cout << "overflow\n";
        } else {
            std::cout << sum << "\n";
        }
    }

    return 0;
}

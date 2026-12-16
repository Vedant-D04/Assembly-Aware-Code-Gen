#include <iostream>
#include <string>
#include <algorithm>

std::string addLargeNumbers(const std::string& num1, const std::string& num2) {
    int len1 = num1.size();
    int len2 = num2.size();
    int maxSize = std::max(len1, len2);
    std::string result(maxSize + 1, '0'); // Extra space for potential carry
    int carry = 0;

    for (int i = 0; i < maxSize; ++i) {
        int digit1 = (i < len1) ? num1[len1 - 1 - i] - '0' : 0;
        int digit2 = (i < len2) ? num2[len2 - 1 - i] - '0' : 0;
        int sum = digit1 + digit2 + carry;
        carry = sum / 10;
        result[maxSize - i] = (sum % 10) + '0';
    }

    if (carry > 0) {
        result[0] = carry + '0';
    } else {
        result = result.substr(1); // Remove leading zero if no carry
    }

    return result;
}

int main() {
    int N;
    std::cin >> N;

    while (N--) {
        std::string num1, num2;
        std::cin >> num1 >> num2;

        if (num1.size() > 80 || num2.size() > 80) {
            std::cout << "overflow\n";
            continue;
        }

        std::string sum = addLargeNumbers(num1, num2);

        if (sum.size() > 80) {
            std::cout << "overflow\n";
        } else {
            std::cout << sum << "\n";
        }
    }

    return 0;
}

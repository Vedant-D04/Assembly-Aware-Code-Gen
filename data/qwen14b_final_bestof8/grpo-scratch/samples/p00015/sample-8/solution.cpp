#include <iostream>
#include <string>
#include <algorithm>

std::string addLargeNumbers(const std::string& num1, const std::string& num2) {
    std::string result;
    int carry = 0;
    int i = num1.size() - 1;
    int j = num2.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int digit1 = (i >= 0) ? num1[i] - '0' : 0;
        int digit2 = (j >= 0) ? num2[j] - '0' : 0;
        int sum = digit1 + digit2 + carry;
        carry = sum / 10;
        result.push_back((sum % 10) + '0');
        i--;
        j--;
    }

    std::reverse(result.begin(), result.end());
    return result;
}

bool hasMoreThan80Digits(const std::string& num) {
    return num.size() > 80;
}

int main() {
    int N;
    std::cin >> N;
    while (N--) {
        std::string num1, num2;
        std::cin >> num1 >> num2;

        if (hasMoreThan80Digits(num1) || hasMoreThan80Digits(num2)) {
            std::cout << "overflow" << std::endl;
        } else {
            std::string sum = addLargeNumbers(num1, num2);
            if (hasMoreThan80Digits(sum)) {
                std::cout << "overflow" << std::endl;
            } else {
                std::cout << sum << std::endl;
            }
        }
    }
    return 0;
}

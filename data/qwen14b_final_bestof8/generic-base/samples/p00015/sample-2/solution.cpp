#include <iostream>
#include <string>
#include <vector>

std::string addLargeNumbers(const std::string& a, const std::string& b) {
    std::string result;
    int carry = 0;
    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int digitA = i >= 0 ? a[i--] - '0' : 0;
        int digitB = j >= 0 ? b[j--] - '0' : 0;
        int sum = digitA + digitB + carry;
        carry = sum / 10;
        result += std::to_string(sum % 10);
    }

    std::reverse(result.begin(), result.end());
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
        } else {
            std::string sum = addLargeNumbers(num1, num2);
            if (sum.size() > 80) {
                std::cout << "overflow\n";
            } else {
                std::cout << sum << "\n";
            }
        }
    }

    return 0;
}

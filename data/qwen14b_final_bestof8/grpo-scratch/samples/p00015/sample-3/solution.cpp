#include <iostream>
#include <vector>
#include <string>

std::string addLargeNumbers(const std::string& num1, const std::string& num2) {
    std::string result;
    int carry = 0;
    int i = num1.size() - 1;
    int j = num2.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += num1[i--] - '0';
        if (j >= 0) sum += num2[j--] - '0';
        carry = sum / 10;
        result += std::to_string(sum % 10);
    }

    std::reverse(result.begin(), result.end());
    return result;
}

int main() {
    int N;
    std::cin >> N;

    for (int i = 0; i < N; ++i) {
        std::string num1, num2;
        std::cin >> num1 >> num2;

        std::string sum = addLargeNumbers(num1, num2);

        if (sum.size() > 80) {
            std::cout << "overflow" << std::endl;
        } else {
            std::cout << sum << std::endl;
        }
    }

    return 0;
}

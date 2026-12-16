#include <iostream>
#include <vector>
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

int main() {
    int N;
    std::cin >> N;
    std::vector<std::string> results;

    for (int k = 0; k < N; ++k) {
        std::string num1, num2;
        std::cin >> num1 >> num2;

        if (num1.size() > 80 || num2.size() > 80) {
            results.push_back("overflow");
        } else {
            std::string sum = addLargeNumbers(num1, num2);
            if (sum.size() > 80) {
                results.push_back("overflow");
            } else {
                results.push_back(sum);
            }
        }
    }

    for (const auto& result : results) {
        std::cout << result << std::endl;
    }

    return 0;
}

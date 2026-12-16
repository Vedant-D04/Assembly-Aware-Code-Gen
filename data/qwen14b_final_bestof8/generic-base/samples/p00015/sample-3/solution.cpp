#include <iostream>
#include <string>
#include <vector>

std::string addLargeNumbers(const std::string& a, const std::string& b) {
    std::string result;
    int carry = 0;
    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int digitA = (i >= 0) ? a[i] - '0' : 0;
        int digitB = (j >= 0) ? b[j] - '0' : 0;
        int sum = digitA + digitB + carry;
        carry = sum / 10;
        result.push_back('0' + sum % 10);
        if (i >= 0) --i;
        if (j >= 0) --j;
    }

    std::reverse(result.begin(), result.end());
    return result;
}

int main() {
    int N;
    std::cin >> N;
    std::vector<std::string> results(N);

    for (int i = 0; i < N; ++i) {
        std::string num1, num2;
        std::cin >> num1 >> num2;
        std::string sum = addLargeNumbers(num1, num2);
        if (sum.size() > 80) {
            results[i] = "overflow";
        } else {
            results[i] = sum;
        }
    }

    for (const auto& result : results) {
        std::cout << result << '\n';
    }

    return 0;
}

#include <iostream>
#include <string>

std::string getChampernowneDigits(long long N, int K) {
    std::string result;
    long long currentNumber = 1;
    long long totalDigits = 0;

    while (result.length() < K) {
        long long numDigits = std::to_string(currentNumber).length();
        if (totalDigits + numDigits >= N - 1) {
            long long start = std::max(0LL, N - totalDigits - 1);
            result += std::to_string(currentNumber).substr(start);
        }
        totalDigits += numDigits;
        ++currentNumber;
    }

    return result.substr(0, K);
}

int main() {
    long long N;
    int K;
    while (std::cin >> N >> K) {
        if (N == 0 && K == 0) break;
        std::cout << getChampernowneDigits(N, K) << std::endl;
    }
    return 0;
}

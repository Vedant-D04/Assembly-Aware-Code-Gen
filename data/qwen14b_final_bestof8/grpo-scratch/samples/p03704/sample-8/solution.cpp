#include <iostream>
#include <string>
#include <algorithm>

long long reverse_number(long long n) {
    std::string s = std::to_string(n);
    std::reverse(s.begin(), s.end());
    return std::stoll(s);
}

int count_valid_N(long long D) {
    int count = 0;
    for (int k = 1; k <= 10; ++k) { // k is the number of digits in N
        long long max_D_for_k_digits = 9 * (std::pow(10, k) - 1);
        if (D > max_D_for_k_digits) continue;
        
        for (long long N = std::pow(10, k - 1); N < std::pow(10, k); ++N) {
            if (reverse_number(N) == N + D) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    long long D;
    std::cin >> D;
    std::cout << count_valid_N(D) << std::endl;
    return 0;
}

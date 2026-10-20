#include <numeric>
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int A, B, K;
    std::cin >> A >> B >> K;

    // Find the greatest common divisor (GCD) of A and B
    int gcd = std::gcd(A, B);

    // Vector to store all divisors of the GCD
    std::vector<int> divisors;

    // Find all divisors of the GCD
    for (int i = 1; i <= gcd; ++i) {
        if (gcd % i == 0) {
            divisors.push_back(i);
        }
    }

    // The K-th largest divisor is the (size - K)-th element in the sorted list of divisors
    int kth_largest_divisor = divisors[divisors.size() - K];

    // Output the result
    std::cout << kth_largest_divisor << std::endl;

    return 0;
}

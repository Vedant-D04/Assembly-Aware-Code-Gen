#include <iostream>
#include <cmath>

int main() {
    long long A, B;
    std::cin >> A >> B;
    
    // Compute GCD of A and B
    long long gcd = A;
    while (B != 0) {
        long long temp = B;
        B = gcd % B;
        gcd = temp;
    }
    
    // Count distinct prime factors of gcd
    int count = 0;
    for (long long i = 2; i * i <= gcd; ++i) {
        if (gcd % i == 0) {
            ++count;
            while (gcd % i == 0) {
                gcd /= i;
            }
        }
    }
    if (gcd > 1) ++count; // Account for the last prime factor if any
    
    std::cout << count << std::endl;
    return 0;
}

#include <iostream>
#include <cmath>

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int countDistinctPrimes(long long n) {
    int count = 0;
    if (n % 2 == 0) {
        count++;
        while (n % 2 == 0) n /= 2;
    }
    for (long long i = 3; i <= std::sqrt(n); i += 2) {
        if (n % i == 0) {
            count++;
            while (n % i == 0) n /= i;
        }
    }
    if (n > 2) count++;
    return count;
}

int main() {
    long long A, B;
    std::cin >> A >> B;
    
    long long g = gcd(A, B);
    std::cout << countDistinctPrimes(g) << std::endl;
    
    return 0;
}

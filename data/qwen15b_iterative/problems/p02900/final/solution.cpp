#include <iostream>
#include <vector>
#include <algorithm>

// Function to calculate the greatest common divisor (GCD) of two numbers
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to check if two numbers are coprime
bool areCoprime(long long a, long long b) {
    return gcd(a, b) == 1;
}

// Function to find the maximum number of coprime divisors
int maxCoprimeDivisors(long long a, long long b) {
    std::vector<long long> divisorsA, divisorsB;
    
    // Find all divisors of A
    for (long long i = 1; i <= sqrt(a); ++i) {
        if (a % i == 0) {
            divisorsA.push_back(i);
            if (i != a / i) {
                divisorsA.push_back(a / i);
            }
        }
    }
    
    // Find all divisors of B
    for (long long i = 1; i <= sqrt(b); ++i) {
        if (b % i == 0) {
            divisorsB.push_back(i);
            if (i != b / i) {
                divisorsB.push_back(b / i);
            }
        }
    }
    
    int count = 0;
    for (auto& dA : divisorsA) {
        for (auto& dB : divisorsB) {
            if (areCoprime(dA, dB)) {
                count++;
            }
        }
    }
    
    return count;
}

int main() {
    long long A, B;
    std::cin >> A >> B;
    
    std::cout << maxCoprimeDivisors(A, B) << std::endl;
    
    return 0;
}

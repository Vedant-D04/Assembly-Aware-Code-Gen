#include <iostream>
#include <vector>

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
    int count = 0;
    // Iterate through possible divisors up to the square root of the smaller number
    for (long long i = 1; i <= std::min(a, b); ++i) {
        if (a % i == 0 && b % i == 0 && areCoprime(i, j)) {
            count++;
        }
    }
    return count;
}

int main() {
    long long a, b;
    std::cin >> a >> b;
    std::cout << maxCoprimeDivisors(a, b) << std::endl;
    return 0;
}

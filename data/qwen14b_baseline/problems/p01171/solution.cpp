#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to calculate the largest prime factor and the sum of other prime factors
pair<int, int> primeFactors(int n) {
    int largestPrime = -1;
    int sumOfPrimes = 0;
    
    // Check for number of 2s that divide n
    while (n % 2 == 0) {
        if (largestPrime == -1) largestPrime = 2;
        else if (largestPrime != 2) sumOfPrimes += 2;
        n /= 2;
    }
    
    // n must be odd at this point, so a skip of 2 (i.e., i = i + 2) can be used
    for (int i = 3; i <= sqrt(n); i += 2) {
        // While i divides n, add i and divide n
        while (n % i == 0) {
            if (largestPrime == -1) largestPrime = i;
            else if (largestPrime != i) sumOfPrimes += i;
            n /= i;
        }
    }
    
    // This condition is to check if n is a prime number greater than 2
    if (n > 2) {
        if (largestPrime == -1) largestPrime = n;
        else sumOfPrimes += n;
    }
    
    return {largestPrime, sumOfPrimes};
}

// Function to calculate the key number
int keyNumber(int n) {
    auto [largestPrime, sumOfPrimes] = primeFactors(n);
    return largestPrime - sumOfPrimes;
}

int main() {
    int a, b;
    while (cin >> a >> b) {
        if (a == 0 && b == 0) break;
        int keyA = keyNumber(a);
        int keyB = keyNumber(b);
        if (keyA > keyB) {
            cout << "a" << endl;
        } else {
            cout << "b" << endl;
        }
    }
    return 0;
}

#include <iostream>
#include <unordered_set>

using namespace std;

// Function to compute the GCD using the Euclidean algorithm
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to find all distinct prime factors of a number
int countDistinctPrimeFactors(long long n) {
    unordered_set<long long> primeFactors;
    
    // Check for number of 2s that divide n
    while (n % 2 == 0) {
        primeFactors.insert(2);
        n /= 2;
    }
    
    // Check for odd factors from 3 onwards
    for (long long i = 3; i * i <= n; i += 2) {
        while (n % i == 0) {
            primeFactors.insert(i);
            n /= i;
        }
    }
    
    // If n is a prime number greater than 2
    if (n > 2) {
        primeFactors.insert(n);
    }
    
    return primeFactors.size();
}

int main() {
    long long A, B;
    cin >> A >> B;
    
    long long g = gcd(A, B);
    int result = countDistinctPrimeFactors(g);
    
    cout << result << endl;
    
    return 0;
}

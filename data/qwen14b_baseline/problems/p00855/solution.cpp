#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

// Function to generate all prime numbers up to the 100000th prime
vector<int> generatePrimes() {
    vector<int> primes;
    int num = 2;
    while (primes.size() < 100000) {
        if (isPrime(num)) {
            primes.push_back(num);
        }
        num++;
    }
    return primes;
}

int main() {
    vector<int> primes = generatePrimes();
    vector<int> gaps(1299709 + 1, 0);

    // Calculate prime gaps
    for (size_t i = 1; i < primes.size(); ++i) {
        int start = primes[i - 1] + 1;
        int end = primes[i] - 1;
        for (int j = start; j <= end; ++j) {
            gaps[j] = primes[i] - primes[i - 1];
        }
    }

    int k;
    while (cin >> k && k != 0) {
        cout << gaps[k] << endl;
    }

    return 0;
}

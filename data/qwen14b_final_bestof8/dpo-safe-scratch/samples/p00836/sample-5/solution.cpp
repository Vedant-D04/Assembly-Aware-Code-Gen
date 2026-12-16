#include <iostream>
#include <vector>

using namespace std;

// Function to generate all prime numbers up to n using the Sieve of Eratosthenes
vector<int> generatePrimes(int n) {
    vector<bool> isPrime(n + 1, true);
    vector<int> primes;
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= n; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return primes;
}

// Function to count the number of ways a number can be represented as a sum of consecutive primes
int countConsecutivePrimeSums(int num, const vector<int>& primes) {
    int count = 0;
    int n = primes.size();
    for (int start = 0; start < n; ++start) {
        int sum = 0;
        for (int end = start; end < n && sum < num; ++end) {
            sum += primes[end];
            if (sum == num) {
                ++count;
            }
        }
    }
    return count;
}

int main() {
    // Generate all prime numbers up to 10,000
    vector<int> primes = generatePrimes(10000);

    int num;
    while (cin >> num && num != 0) {
        // Count the number of representations for the current number
        int result = countConsecutivePrimeSums(num, primes);
        // Output the result
        cout << result << endl;
    }

    return 0;
}

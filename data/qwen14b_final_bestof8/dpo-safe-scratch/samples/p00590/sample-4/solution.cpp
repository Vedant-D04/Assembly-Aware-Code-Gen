#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

int main() {
    int n;
    while (cin >> n) {
        int count = 0;
        vector<int> primes;
        
        // Find all prime numbers up to n
        for (int i = 2; i <= n; ++i) {
            if (is_prime(i)) {
                primes.push_back(i);
            }
        }
        
        int m = primes.size();
        // Check pairs (primes[i], primes[m-1-i])
        for (int i = 0; i < m / 2; ++i) {
            if (primes[i] + primes[m - 1 - i] == n + 1) {
                count++;
            }
        }
        
        // If m is odd, check the middle element
        if (m % 2 == 1 && primes[m / 2] * 2 == n + 1) {
            count++;
        }
        
        cout << count << endl;
    }
    return 0;
}

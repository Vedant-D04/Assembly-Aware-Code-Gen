#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i <= sqrt(num); i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

// Function to generate a list of prime numbers up to a given limit
vector<int> generate_primes(int limit) {
    vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

// Function to count the number of prime pairs for a given even number
int count_goldbach_pairs(int n, const vector<int>& primes) {
    int count = 0;
    for (size_t i = 0; i < primes.size(); ++i) {
        int p1 = primes[i];
        int p2 = n - p1;
        if (p2 < p1) break; // Since we don't want to count (p1, p2) and (p2, p1) separately
        if (is_prime(p2)) {
            count++;
        }
    }
    return count;
}

int main() {
    int n;
    vector<int> primes = generate_primes(214); // Generate primes up to the maximum possible input (2^15 - 1)

    while (cin >> n) {
        if (n == 0) break;
        cout << count_goldbach_pairs(n, primes) << endl;
    }

    return 0;
}

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N) {
        vector<int> primes;
        primes.reserve(N);

        // Collect all prime numbers up to N
        for (int i = 2; i <= N; ++i) {
            if (is_prime(i)) {
                primes.push_back(i);
            }
        }

        int count = 0;
        int size = primes.size();

        // Count pairs of primes
        for (int i = 0; i < size / 2; ++i) {
            if (primes[i] + primes[size - i - 1] > N) break;
            ++count;
        }

        cout << count << '\n';
    }

    return 0;
}

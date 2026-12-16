#include <iostream>
#include <vector>
using namespace std;

// Function to find all prime factors and their highest powers
vector<pair<long long, int>> primeFactors(long long n) {
    vector<pair<long long, int>> factors;
    // Check for number of 2s that divide n
    int count = 0;
    while (n % 2 == 0) {
        n /= 2;
        count++;
    }
    if (count > 0) factors.push_back({2, count});

    // n must be odd at this point, so we can skip even numbers
    for (long long i = 3; i * i <= n; i += 2) {
        count = 0;
        while (n % i == 0) {
            n /= i;
            count++;
        }
        if (count > 0) factors.push_back({i, count});
    }

    // This condition is to check if n is a prime number greater than 2
    if (n > 2) factors.push_back({n, 1});

    return factors;
}

int main() {
    long long N;
    cin >> N;

    if (N == 1) {
        cout << 0 << endl;
        return 0;
    }

    vector<pair<long long, int>> factors = primeFactors(N);
    int maxOperations = 0;

    for (auto &factor : factors) {
        maxOperations += factor.second;
    }

    cout << maxOperations << endl;
    return 0;
}

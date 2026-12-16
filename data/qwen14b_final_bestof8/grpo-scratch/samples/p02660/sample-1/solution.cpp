#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

vector<int> prime_factors(long long n) {
    vector<int> factors;
    // Check for number of 2s that divide n
    while (n % 2 == 0) {
        factors.push_back(2);
        n /= 2;
    }
    // n must be odd at this point, so a skip of 2 (i.e., i = i + 2) can be used
    for (long long i = 3; i <= sqrt(n); i += 2) {
        // While i divides n, add i and divide n
        while (n % i == 0) {
            factors.push_back(i);
            n /= i;
        }
    }
    // This condition is to check if n is a prime number greater than 2
    if (n > 2) {
        factors.push_back(n);
    }
    return factors;
}

int max_operations(long long N) {
    vector<int> factors = prime_factors(N);
    int count = 0;
    long long current = 1;
    sort(factors.begin(), factors.end());
    
    for (size_t i = 0; i < factors.size(); ) {
        int p = factors[i];
        long long z = p;
        int e = 1;
        // Find the highest power of p that divides N
        while (i + 1 < factors.size() && factors[i + 1] == p) {
            ++e;
            z *= p;
            ++i;
        }
        // Increment count and update N
        count++;
        N /= z;
        ++i;
    }
    return count;
}

int main() {
    long long N;
    cin >> N;
    cout << max_operations(N) << endl;
    return 0;
}

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to find all prime factors and their highest powers
vector<pair<long long, int>> primeFactors(long long n) {
    vector<pair<long long, int>> factors;
    // Check for number of 2s
    if (n % 2 == 0) {
        int count = 0;
        while (n % 2 == 0) {
            n /= 2;
            count++;
        }
        factors.push_back({2, count});
    }
    // Check for odd factors
    for (long long i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0) {
            int count = 0;
            while (n % i == 0) {
                n /= i;
                count++;
            }
            factors.push_back({i, count});
        }
    }
    // If n is a prime number greater than 2
    if (n > 2) {
        factors.push_back({n, 1});
    }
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
    int result = 0;
    
    for (const auto& factor : factors) {
        result += factor.second;
    }
    
    cout << result << endl;
    
    return 0;
}

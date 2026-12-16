#include <bits/stdc++.h>
using namespace std;

// Function to perform prime factorization
vector<int> primeFactors(int n) {
    vector<int> factors;
    // Check for number of 2s that divide n
    while (n % 2 == 0) {
        factors.push_back(2);
        n /= 2;
    }
    // n must be odd at this point, so a skip of 2 (i.e., i = i + 2) can be used
    for (int i = 3; i * i <= n; i += 2) {
        // While i divides n, add i and divide n
        while (n % i == 0) {
            factors.push_back(i);
            n /= i;
        }
    }
    // This condition is to check if n is a prime number greater than 2
    if (n > 2)
        factors.push_back(n);
    return factors;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long a, b;
    cin >> a >> b;
    
    // Calculate GCD using bitwise operations for efficiency
    long long gcd = a;
    while (b != 0) {
        long long temp = b;
        b = gcd % b;
        gcd = temp;
    }
    
    // Get prime factors of the GCD
    vector<int> factors = primeFactors(gcd);
    
    // Output the size of the set of unique prime factors plus one for the number 1
    cout << factors.size() + 1 << '\n';
    
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Function to perform prime factorization and return unique primes
int unique_prime_factors(ll n) {
    int count = 0;
    // Check for number of 2s that divide n
    if (n % 2 == 0) {
        count++;
        while (n % 2 == 0) n /= 2;
    }
    // n must be odd at this point, thus skip even numbers
    for (ll i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            count++;
            while (n % i == 0) n /= i;
        }
    }
    // This condition is to check if n is a prime number greater than 2
    if (n > 2) count++;
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll A, B;
    cin >> A >> B;
    
    // Get unique prime factors for A and B
    int unique_primes_A = unique_prime_factors(A);
    int unique_primes_B = unique_prime_factors(B);
    
    // The result is the sum of unique primes from both A and B
    int result = unique_primes_A + unique_primes_B;
    
    cout << result << '\n';
    
    return 0;
}

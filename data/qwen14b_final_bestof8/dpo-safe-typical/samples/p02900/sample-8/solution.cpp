#include <iostream>
#include <cmath>

using namespace std;

typedef long long ll;

// Function to calculate GCD using Euclidean algorithm
ll gcd(ll a, ll b) {
    while (b != 0) {
        ll temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to find the number of distinct prime factors
int distinct_prime_factors(ll n) {
    int count = 0;
    
    // Check divisibility by 2
    if (n % 2 == 0) {
        count++;
        while (n % 2 == 0)
            n /= 2;
    }
    
    // Check divisibility by odd numbers up to sqrt(n)
    for (ll i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            count++;
            while (n % i == 0)
                n /= i;
        }
    }
    
    // If n is still greater than 2, it is a prime number
    if (n > 2)
        count++;
    
    return count;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll a, b;
    cin >> a >> b;
    
    ll g = gcd(a, b);
    
    // The number of distinct prime factors of gcd(a, b) + 1 is the answer
    cout << distinct_prime_factors(g) + 1 << '\n';
    
    return 0;
}

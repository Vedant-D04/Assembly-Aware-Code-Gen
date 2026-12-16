#include <iostream>
#include <vector>
#include <cmath>

typedef long long ll;

std::vector<std::pair<ll, ll>> prime_factorize(ll n) {
    std::vector<std::pair<ll, ll>> factors;
    
    // Check for number of 2s that divide n
    ll count = 0;
    while (n % 2 == 0) {
        count++;
        n /= 2;
    }
    if (count > 0) {
        factors.emplace_back(2, count);
    }
    
    // n must be odd at this point, thus a skip of 2 (i.e., i = i + 2) can be used
    for (ll i = 3; i <= std::sqrt(n); i += 2) {
        count = 0;
        while (n % i == 0) {
            count++;
            n /= i;
        }
        if (count > 0) {
            factors.emplace_back(i, count);
        }
    }
    
    // This condition is to check if n is a prime number greater than 2
    if (n > 2) {
        factors.emplace_back(n, 1);
    }
    
    return factors;
}

int main() {
    ll N;
    std::cin >> N;
    
    int cnt = 0;
    for (const auto& factor : prime_factorize(N)) {
        int n = 1;
        int remaining_exponent = factor.second;
        
        // Unrolled loop for efficiency
        while (remaining_exponent >= n) {
            cnt++;
            remaining_exponent -= n;
            n++;
        }
    }
    
    std::cout << cnt << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Function to check if a number is prime
bool is_prime(ll n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (ll i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Function to find the maximum number of times the operation can be applied
int max_operations(ll N) {
    int ans = 0;
    for (ll p = 2; p * p <= N; ++p) {
        if (N % p == 0 && is_prime(p)) {
            int cnt = 0;
            while (N % p == 0) {
                N /= p;
                ++cnt;
            }
            ans += cnt;
        }
    }
    if (N > 1) {
        // N itself is a prime number
        ++ans;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll N;
    cin >> N;
    
    cout << max_operations(N) << '\n';
    
    return 0;
}

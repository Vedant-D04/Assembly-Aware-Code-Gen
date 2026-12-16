#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b) {
        ll t = b;
        b = a % b;
        a = t;
    }
    return a;
}

void prime_factors(ll n, unordered_map<ll, int>& factors) {
    for (ll i = 2; i * i <= n; ++i) {
        while (n % i == 0) {
            factors[i]++;
            n /= i;
        }
    }
    if (n > 1) {
        factors[n]++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll A, B;
    cin >> A >> B;
    ll G = gcd(A, B);

    unordered_map<ll, int> factors;
    prime_factors(G, factors);

    int result = 0;
    for (auto& p : factors) {
        result++;
    }

    cout << result << '\n';

    return 0;
}

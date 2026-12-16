#include <iostream>
#include <vector>
#include <cmath>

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll A, B;
    cin >> A >> B;

    ll g = gcd(A, B);
    vector<int> primes;

    for (int i = 2; i <= sqrt(g); ++i) {
        if (g % i == 0) {
            primes.push_back(i);
            while (g % i == 0) {
                g /= i;
            }
        }
    }

    if (g > 1) {
        primes.push_back(g);
    }

    cout << primes.size() + 1 << '\n';

    return 0;
}

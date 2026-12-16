#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll A, B;
    cin >> A >> B;

    ll g = gcd(A, B);

    int prime_count = 0;
    for (ll i = 2; i * i <= g; ++i) {
        if (g % i == 0) {
            prime_count++;
            while (g % i == 0) {
                g /= i;
            }
        }
    }
    if (g > 1) {
        prime_count++;
    }

    cout << prime_count << '\n';

    return 0;
}

#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y / 2);
    p = (p * p) % MOD;
    if (y % 2) p = (p * x) % MOD;
    return p;
}

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int &x : h) cin >> x;

    ll result = 1;
    for (int i = 0; i < N - 1; ++i) {
        int diff = min(h[i], h[i + 1]) - 1;
        result = (result * power(2, diff)) % MOD;
    }

    cout << result << endl;
    return 0;
}

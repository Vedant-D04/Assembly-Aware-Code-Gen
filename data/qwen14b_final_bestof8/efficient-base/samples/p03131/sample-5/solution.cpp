#include <iostream>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll K, A, B;
    cin >> K >> A >> B;

    if (B <= A + 1) {
        // If exchanging yen for biscuits doesn't give any advantage, just hit the pocket K times
        cout << K << '\n';
        return 0;
    }

    // Calculate the maximum number of biscuits
    ll max_biscuits = 0;
    for (ll x = 0; x <= K; ++x) {
        ll biscuits = x + (K - x) / A * B;
        max_biscuits = max(max_biscuits, biscuits);
    }

    cout << max_biscuits << '\n';

    return 0;
}

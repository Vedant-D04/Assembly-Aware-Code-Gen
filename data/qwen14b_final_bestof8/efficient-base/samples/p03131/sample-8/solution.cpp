#include <iostream>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll K, A, B;
    cin >> K >> A >> B;

    if (A > B) {
        cout << K << '\n';
    } else {
        ll x = min(K, (K * A) / (A + B));
        ll biscuits = K - x + (x * (B - A)) / A;
        cout << biscuits << '\n';
    }

    return 0;
}

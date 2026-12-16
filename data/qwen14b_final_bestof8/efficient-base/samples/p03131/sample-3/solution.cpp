#include <iostream>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll K, A, B;
    cin >> K >> A >> B;

    // If exchanging biscuits for yen and then back to biscuits doesn't help, just hit the pocket K times
    if (B <= A + 1) {
        cout << K << '\n';
        return 0;
    }

    // Initial number of biscuits
    ll biscuits = 0;
    ll yen = 0;

    // First, exchange as many biscuits as possible to get yen
    while (biscuits >= A && K > 0) {
        yen += biscuits / A;
        biscuits %= A;
        --K;
    }

    // Then, exchange yen back to biscuits
    while (yen > 0 && K > 0) {
        biscuits += yen * B;
        --K;
    }

    // Finally, hit the pocket the remaining times
    biscuits += K;

    cout << biscuits << '\n';

    return 0;
}

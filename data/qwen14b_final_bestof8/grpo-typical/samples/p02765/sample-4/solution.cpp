#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R;
    cin >> N >> R;

    ll adjustment = max(0LL, 100 * (10 - N));
    ll innerRating = R + adjustment;

    cout << innerRating << '\n';

    return 0;
}

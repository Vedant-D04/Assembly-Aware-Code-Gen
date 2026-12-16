#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<ll> a(n), b(n), need, amari;
    ll bsum = 0;

    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i];
        bsum += b[i];
        if (a[i] < b[i]) {
            need.push_back(b[i] - a[i]);
        } else if (a[i] > b[i]) {
            amari.push_back(a[i] - b[i]);
        }
    }

    sort(amari.begin(), amari.rbegin());

    ll needsum = accumulate(need.begin(), need.end(), 0LL);
    if (needsum > accumulate(amari.begin(), amari.end(), 0LL)) {
        cout << -1 << '\n';
    } else {
        int ans = need.size();
        for (ll x : amari) {
            if (needsum > 0) {
                ans++;
                needsum -= x;
            }
        }
        cout << ans << '\n';
    }

    return 0;
}

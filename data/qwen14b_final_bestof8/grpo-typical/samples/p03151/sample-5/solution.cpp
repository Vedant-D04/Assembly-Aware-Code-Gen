#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

int main() {
    int n;
    cin >> n;
    vector<ll> a(n), b(n);
    ll asum = 0, bsum = 0;
    vector<ll> need, amari;

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        asum += a[i];
    }

    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        bsum += b[i];
        if (a[i] < b[i]) {
            need.push_back(b[i] - a[i]);
        } else if (a[i] > b[i]) {
            amari.push_back(a[i] - b[i]);
        }
    }

    if (asum != bsum) {
        cout << -1 << '\n';
        return 0;
    }

    sort(need.begin(), need.end());
    sort(amari.rbegin(), amari.rend());

    int ans = 0;
    ll needsum = accumulate(need.begin(), need.end(), 0LL);

    for (size_t i = 0; i < amari.size() && needsum > 0; ++i) {
        needsum -= amari[i];
        ++ans;
    }

    if (needsum > 0) {
        cout << -1 << '\n';
    } else {
        cout << ans << '\n';
    }

    return 0;
}

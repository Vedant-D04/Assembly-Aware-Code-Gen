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
    vector<ll> a(n), b(n);
    ll asum = 0, bsum = 0, needsum = 0, ans = 0;

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        asum += a[i];
    }

    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        bsum += b[i];
        if (a[i] < b[i]) {
            needsum += b[i] - a[i];
        }
    }

    if (asum != bsum) {
        cout << -1 << '\n';
        return 0;
    }

    sort(a.begin(), a.end(), greater<ll>());
    sort(b.begin(), b.end(), greater<ll>());

    int i = 0, j = 0;
    while (i < n && j < n) {
        if (a[i] > b[j]) {
            ans++;
            needsum -= (a[i] - b[j]);
            i++;
            j++;
        } else if (a[i] == b[j]) {
            i++;
            j++;
        } else {
            j++;
        }
    }

    if (needsum > 0) {
        cout << -1 << '\n';
    } else {
        cout << ans << '\n';
    }

    return 0;
}

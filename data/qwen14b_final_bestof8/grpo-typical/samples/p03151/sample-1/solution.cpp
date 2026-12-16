#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<int> a(n), b(n);
    ll asum = 0, bsum = 0;

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        asum += a[i];
    }

    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        bsum += b[i];
    }

    if (asum != bsum) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> need, amari;

    for (int i = 0; i < n; ++i) {
        if (a[i] < b[i]) {
            need.push_back(b[i] - a[i]);
        } else if (a[i] > b[i]) {
            amari.push_back(a[i] - b[i]);
        }
    }

    sort(amari.begin(), amari.end(), greater<int>());
    int ans = need.size();
    ll needsum = accumulate(need.begin(), need.end(), 0LL);

    for (int i = 0; i < amari.size(); ++i) {
        if (needsum > 0) {
            needsum -= amari[i];
            if (needsum <= 0) {
                break;
            }
        }
    }

    if (needsum > 0) {
        cout << -1 << '\n';
    } else {
        cout << ans << '\n';
    }

    return 0;
}

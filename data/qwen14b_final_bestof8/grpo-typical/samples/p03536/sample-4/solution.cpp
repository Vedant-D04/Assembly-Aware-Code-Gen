#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

signed main() {
    int n;
    cin >> n;
    vector<pair<int, int>> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i].first >> p[i].second;
        p[i].first += p[i].second;
    }
    sort(p.begin(), p.end());

    int sum = 0, res = 0;
    for (int i = 0; i < n; ++i) {
        if (sum <= p[i].first) {
            sum += p[i].second;
            ++res;
        }
    }
    cout << res << '\n';
}

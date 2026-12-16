#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int m;
    cin >> m;
    vector<int> b(m);
    for (int i = 0; i < m; ++i) cin >> b[i];

    vector<int> res;
    res.reserve(n); // Reserve space to avoid reallocations

    for (int x : a) {
        if (!binary_search(b.begin(), b.end(), x)) {
            res.push_back(x);
        }
    }

    for (int x : res) cout << x << '\n';

    return 0;
}

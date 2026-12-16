#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    multiset<int> medians;
    for (int l = 0; l < n; ++l) {
        multiset<int> window;
        for (int r = l; r < n; ++r) {
            window.insert(a[r]);
            if (window.size() == 1 || window.size() % 2 == 1) {
                medians.insert(*next(window.begin(), window.size() / 2));
            } else {
                medians.insert(min(*next(window.begin(), window.size() / 2 - 1), *next(window.begin(), window.size() / 2)));
            }
        }
    }

    auto it = next(medians.begin(), medians.size() / 2);
    cout << *it << "\n";

    return 0;
}

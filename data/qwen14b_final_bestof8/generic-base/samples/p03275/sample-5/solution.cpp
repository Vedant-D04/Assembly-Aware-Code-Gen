#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<int> medians;
    for (int l = 0; l < n; ++l) {
        multiset<int> window;
        for (int r = l; r < n; ++r) {
            window.insert(a[r]);
            if ((r - l + 1) % 2 == 1) {
                auto it = window.begin();
                advance(it, (r - l + 1) / 2);
                medians.push_back(*it);
            }
        }
    }

    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << '\n';

    return 0;
}

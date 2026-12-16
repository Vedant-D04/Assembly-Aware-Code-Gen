#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }

    long long cost = 0;
    for (int i = 0; i < n - 1; ++i) {
        auto min_it = min_element(w.begin() + i, w.end());
        cost += *min_it + w[i];
        iter_swap(min_it, w.begin() + i);
    }

    cout << cost << '\n';

    return 0;
}

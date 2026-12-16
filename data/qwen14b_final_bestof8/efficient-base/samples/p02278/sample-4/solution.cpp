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

    // Sort the array while calculating the minimum cost
    long long min_cost = 0;
    for (int i = 0; i < n; ++i) {
        auto it = min_element(w.begin() + i, w.end());
        if (it != w.begin() + i) {
            min_cost += *it + *(w.begin() + i);
            iter_swap(it, w.begin() + i);
        }
    }

    cout << min_cost << '\n';

    return 0;
}

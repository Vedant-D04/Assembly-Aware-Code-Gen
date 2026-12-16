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

    // Sort the array
    sort(w.begin(), w.end());

    // Calculate the minimum cost
    long long min_cost = 0;
    for (int i = 0; i < n / 2; ++i) {
        min_cost += w[i] + w[n - 1 - i];
    }

    cout << min_cost << '\n';

    return 0;
}

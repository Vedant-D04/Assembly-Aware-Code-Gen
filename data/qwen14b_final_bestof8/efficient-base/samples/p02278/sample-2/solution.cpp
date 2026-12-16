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

    // Sort the array and calculate the cost
    sort(w.begin(), w.end());

    for (int i = 0; i < n - 1; ++i) {
        cost += w[i];
    }

    cout << cost << '\n';

    return 0;
}

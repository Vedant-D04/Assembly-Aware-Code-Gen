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

    // Sort the array
    sort(w.begin(), w.end());

    // Calculate the minimum cost to sort the array
    for (int i = 1; i < n; ++i) {
        cost += w[i] + w[i - 1];
    }

    cout << cost << '\n';

    return 0;
}

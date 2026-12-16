#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X;
    cin >> N >> X;

    vector<int> m(N);
    int total = 0;
    for (int i = 0; i < N; ++i) {
        cin >> m[i];
        total += m[i];
    }

    // First, we need to make at least one of each type
    int remaining = X - total;
    int max_doughnuts = N;

    // Now, we try to maximize the number of additional doughnuts
    sort(m.begin(), m.end());

    // Try to add as many of the smallest doughnuts as possible
    for (int i = 0; i < N && remaining >= m[i]; ++i) {
        int count = remaining / m[i];
        max_doughnuts += count;
        remaining -= count * m[i];
    }

    cout << max_doughnuts << '\n';

    return 0;
}

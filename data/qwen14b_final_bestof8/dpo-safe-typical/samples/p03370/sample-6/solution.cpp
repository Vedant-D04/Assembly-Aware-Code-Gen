#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.sync_with_stdio(false);
    cin.tie(nullptr);

    size_t n;
    int x;
    cin >> n >> x;

    vector<int> needs(n);
    int sum = 0;
    int min_need = INT_MAX;

    for (size_t i = 0; i < n; ++i) {
        cin >> needs[i];
        sum += needs[i];
        if (needs[i] < min_need) {
            min_need = needs[i];
        }
    }

    int left = x - sum;
    cout << n + (left / min_need) << '\n';

    return 0;
}

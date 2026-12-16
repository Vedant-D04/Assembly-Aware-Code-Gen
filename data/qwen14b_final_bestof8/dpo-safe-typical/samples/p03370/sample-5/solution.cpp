#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X;
    cin >> N >> X;

    vector<int> needs(N);
    int min_need = INT_MAX;
    int total_need = 0;

    for (int i = 0; i < N; ++i) {
        cin >> needs[i];
        min_need = min(min_need, needs[i]);
        total_need += needs[i];
    }

    if (X < total_need) {
        cout << 0 << '\n';
        return 0;
    }

    int remaining = X - total_need;
    int max_doughnuts = N + remaining / min_need;

    cout << max_doughnuts << '\n';

    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> needs(N);
    int total_min = 0;

    for (int i = 0; i < N; ++i) {
        cin >> needs[i];
        total_min += needs[i];
    }

    int X;
    cin >> X;

    int leftover = X - total_min;
    int max_additional = 0;

    for (int i = 0; i < N; ++i) {
        max_additional = max(max_additional, leftover / needs[i]);
    }

    cout << N + max_additional << '\n';

    return 0;
}

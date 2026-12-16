#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    int X;
    cin >> X;

    vector<int> needs(N);
    int total_min = INT_MAX;
    int total_sum = 0;

    for (int i = 0; i < N; ++i) {
        cin >> needs[i];
        total_min = min(total_min, needs[i]);
        total_sum += needs[i];
    }

    int remaining = X - total_sum;
    int max_doughnuts = N + remaining / total_min;

    cout << max_doughnuts << '\n';

    return 0;
}

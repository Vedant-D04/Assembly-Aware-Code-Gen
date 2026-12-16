#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    size_t N;
    cin >> N;
    int X;
    cin >> X;

    vector<int> needs(N);
    int total_min = INT_MAX;
    int total_sum = 0;

    for(auto &e : needs) {
        cin >> e;
        total_sum += e;
        if(e < total_min) {
            total_min = e;
        }
    }

    int remaining = X - total_sum;
    int max_doughnuts = N + (remaining / total_min);

    cout << max_doughnuts << '\n';

    return 0;
}

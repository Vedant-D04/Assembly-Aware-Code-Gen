#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.sync_with_stdio(false);
    cin.tie(nullptr);

    size_t N;
    cin >> N;
    int X;
    cin >> X;

    vector<int> needs(N);
    int totalNeeds = 0;
    int minNeed = INT_MAX;

    for (size_t i = 0; i < N; ++i) {
        cin >> needs[i];
        totalNeeds += needs[i];
        if (needs[i] < minNeed) {
            minNeed = needs[i];
        }
    }

    int remaining = X - totalNeeds;
    int maxDoughnuts = N + (remaining / minNeed);

    cout << maxDoughnuts << '\n';

    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    size_t N;
    cin >> N;
    vector<int> needs(N);
    int totalNeeds = 0;

    for (size_t i = 0; i < N; ++i) {
        cin >> needs[i];
        totalNeeds += needs[i];
    }

    int source;
    cin >> source;

    int remainingMoto = source - totalNeeds;
    int minNeed = *min_element(needs.begin(), needs.end());

    // Avoid division by using integer arithmetic
    int maxAdditionalDoughnuts = remainingMoto / minNeed;

    cout << N + maxAdditionalDoughnuts << '\n';

    return 0;
}

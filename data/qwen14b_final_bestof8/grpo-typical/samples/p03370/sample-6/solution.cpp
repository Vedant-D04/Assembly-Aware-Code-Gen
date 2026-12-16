#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.sync_with_stdio(false);
    cin.tie(nullptr);

    size_t N;
    cin >> N;
    vector<int> needs(N);
    int source;
    cin >> source;

    int total_min_need = INT_MAX;
    int total_needs = 0;
    for (size_t i = 0; i < N; ++i) {
        cin >> needs[i];
        total_needs += needs[i];
        if (needs[i] < total_min_need) {
            total_min_need = needs[i];
        }
    }

    int remaining_moto = source - total_needs;
    int max_additional_doughnuts = remaining_moto / total_min_need;
    cout << N + max_additional_doughnuts << '\n';

    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int N, Ma, Mb;
    cin >> N >> Ma >> Mb;

    vector<int> a(N), b(N), c(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i] >> b[i] >> c[i];
    }

    int min_cost = INT_MAX;
    bool possible = false;

    // Iterate over all possible combinations of packages
    for (int mask = 0; mask < (1 << N); ++mask) {
        int total_a = 0, total_b = 0, total_c = 0;
        for (int j = 0; j < N; ++j) {
            if (mask & (1 << j)) {
                total_a += a[j];
                total_b += b[j];
                total_c += c[j];
            }
        }
        // Check if the current combination satisfies the ratio Ma:Mb
        if (total_a * Mb == total_b * Ma) {
            possible = true;
            min_cost = min(min_cost, total_c);
        }
    }

    if (possible) {
        cout << min_cost << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}

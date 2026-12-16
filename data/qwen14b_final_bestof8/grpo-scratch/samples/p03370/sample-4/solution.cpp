#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;

    vector<int> m(N);
    for (int i = 0; i < N; ++i) {
        cin >> m[i];
    }

    // Sort the requirements in ascending order
    sort(m.begin(), m.end());

    // First, make at least one of each type
    int total_used = 0;
    for (int i = 0; i < N; ++i) {
        total_used += m[i];
    }

    // Remaining Moto after making one of each type
    int remaining = X - total_used;

    // Now, we can make as many additional doughnuts as possible
    // starting from the cheapest one
    int max_doughnuts = N; // At least one of each type
    for (int i = 0; i < N; ++i) {
        if (remaining >= m[i]) {
            max_doughnuts += remaining / m[i];
            remaining %= m[i];
        }
    }

    cout << max_doughnuts << endl;

    return 0;
}

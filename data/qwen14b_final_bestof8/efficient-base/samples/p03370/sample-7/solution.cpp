#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;

    vector<int> m(N);
    int total_min_needed = 0;
    for (int i = 0; i < N; ++i) {
        cin >> m[i];
        total_min_needed += m[i];
    }

    // We have to make at least one of each type
    X -= total_min_needed;
    int max_doughnuts = N;

    // Now we need to maximize the number of additional doughnuts
    sort(m.begin(), m.end());

    // Greedily add doughnuts starting from the smallest requirement
    for (int i = 0; i < N; ++i) {
        while (X >= m[i]) {
            X -= m[i];
            ++max_doughnuts;
        }
    }

    cout << max_doughnuts << '\n';
    return 0;
}

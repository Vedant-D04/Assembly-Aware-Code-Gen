#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> p(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> p[i];
    }

    int swaps = 0;
    for (int i = 1; i <= N; ++i) {
        if (p[i] == i) {
            // Find the next element that can be swapped with p[i]
            for (int j = i + 1; j <= N; ++j) {
                if (p[j] != j) {
                    // Swap p[i] and p[j]
                    swap(p[i], p[j]);
                    ++swaps;
                    break;
                }
            }
        }
    }

    cout << swaps << '\n';
    return 0;
}

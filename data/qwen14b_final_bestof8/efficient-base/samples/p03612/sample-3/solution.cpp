#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> p(N);
    for (int &x : p) cin >> x;

    int swaps = 0;
    for (int i = 0; i < N; ++i) {
        if (p[i] == i + 1) continue;
        int j = i;
        while (p[j] != i + 1) ++j;
        while (j > i) {
            swap(p[j], p[j - 1]);
            ++swaps;
            --j;
        }
    }

    cout << swaps << '\n';
    return 0;
}

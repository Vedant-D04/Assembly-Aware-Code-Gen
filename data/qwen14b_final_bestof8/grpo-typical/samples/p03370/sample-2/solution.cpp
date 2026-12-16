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
    int total = 0;
    int min_need = INT_MAX;
    for (auto &e : needs) {
        cin >> e;
        total += e;
        if (e < min_need) min_need = e;
    }

    if (total > X) {
        cout << 0 << '\n';
    } else {
        int remaining = X - total;
        cout << N + remaining / min_need << '\n';
    }

    return 0;
}

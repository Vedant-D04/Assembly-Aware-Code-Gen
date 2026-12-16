#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X;
    cin >> N >> X;

    vector<int> mi(N);
    int sum = 0;
    for (int i = 0; i < N; ++i) {
        cin >> mi[i];
        sum += mi[i];
    }

    int remaining = X - sum;
    int max_doughnuts = N;

    sort(mi.begin(), mi.end());

    for (int i = 0; i < N; ++i) {
        if (remaining >= mi[i]) {
            max_doughnuts += remaining / mi[i];
            remaining %= mi[i];
        }
    }

    cout << max_doughnuts << '\n';

    return 0;
}

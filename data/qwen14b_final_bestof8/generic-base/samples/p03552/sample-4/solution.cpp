#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Z, W;
    cin >> N >> Z >> W;

    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    if (N == 1) {
        cout << abs(W - a[0]);
        return 0;
    }

    int x = Z, y = W;
    int ans = abs(x - y);

    for (int i = 0; i < N - 1; ++i) {
        if (i % 2 == 0) {
            // X's turn
            if (a[i] > x) {
                x = a[i];
            }
        } else {
            // Y's turn
            if (a[i] < y) {
                y = a[i];
            }
        }
        ans = max(ans, abs(x - y));
    }

    // Final draw
    if (N % 2 == 0) {
        ans = max(ans, abs(x - a[N-1]));
    } else {
        ans = max(ans, abs(y - a[N-1]));
    }

    cout << ans;
    return 0;
}

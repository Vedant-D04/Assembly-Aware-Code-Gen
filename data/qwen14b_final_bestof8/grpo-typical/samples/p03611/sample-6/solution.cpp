#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_SIZE = 100000;
constexpr int INF = 1001001001;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    array<int, MAX_SIZE> a = {};
    int maxi = 0;

    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        if (x > maxi) maxi = x;
        ++a[x];
    }

    int ans = max(a[0] + a[1], a[1] + a[2]);
    for (int i = 1; i < maxi; ++i) {
        ans = max(ans, a[i-1] + a[i] + a[i+1]);
    }

    cout << ans << '\n';

    return 0;
}

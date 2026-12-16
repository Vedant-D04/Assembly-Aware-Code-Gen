#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int N;
    cin >> N;
    vector<int> vec(N), a(100001, 0);
    int maxi = 0;
    for (int i = 0; i < N; i++) {
        cin >> vec[i];
        if (vec[i] > maxi) maxi = vec[i];
        a[vec[i]]++;
    }

    int ans = max(a[0], a[1]);
    for (int i = 1; i <= maxi; i++) {
        int cnt = a[i - 1] + a[i] + a[i + 1];
        if (ans < cnt) ans = cnt;
    }

    cout << ans << '\n';
    return 0;
}

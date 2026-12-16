#include <bits/stdc++.h>
using namespace std;
const int INF = 1001001001;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> vec(N);
    vector<int> a(100000);

    int maxi = 0;
    for (int i = 0; i < N; i++) {
        cin >> vec[i];
        if (vec[i] > maxi) maxi = vec[i];
        a[vec[i]]++;
    }

    int ans = max(a[0], a[1]);
    for (int i = 1; i <= maxi - 2; i += 2) {
        int cnt1 = a[i - 1] + a[i] + a[i + 1];
        int cnt2 = a[i] + a[i + 1] + a[i + 2];
        ans = max({ans, cnt1, cnt2});
    }
    if (maxi % 2 == 1) {
        int cnt = a[maxi - 1] + a[maxi] + a[maxi + 1];
        ans = max(ans, cnt);
    }

    cout << ans << '\n';
    return 0;
}

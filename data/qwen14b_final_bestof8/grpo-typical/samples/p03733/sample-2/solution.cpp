#include <bits/stdc++.h>
using namespace std;

typedef long long LL;

int main() {
    LL n, T;
    cin >> n >> T;
    
    LL t[200001];
    for (LL i = 0; i < n; ++i) {
        cin >> t[i];
    }
    
    t[n] = 1000000000000LL;
    
    LL ans = 0;
    for (LL i = 0; i < n; i += 4) {
        if (i + 3 < n) {
            ans += min(t[i + 1] - t[i], T);
            ans += min(t[i + 2] - t[i + 1], T);
            ans += min(t[i + 3] - t[i + 2], T);
            ans += min(t[i + 4] - t[i + 3], T);
        } else if (i + 2 < n) {
            ans += min(t[i + 1] - t[i], T);
            ans += min(t[i + 2] - t[i + 1], T);
            ans += min(t[i + 3] - t[i + 2], T);
        } else if (i + 1 < n) {
            ans += min(t[i + 1] - t[i], T);
            ans += min(t[i + 2] - t[i + 1], T);
        } else {
            ans += min(t[i + 1] - t[i], T);
        }
    }
    
    cout << ans << '\n';
    
    return 0;
}

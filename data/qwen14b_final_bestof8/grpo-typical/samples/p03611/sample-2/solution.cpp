#include <bits/stdc++.h>
using namespace std;
const int INF = 1001001001;

int main() {
    int N;
    cin >> N;
    vector<int> vec(N), a(100000);
    int maxi = 0;
    
    for (int i = 0; i < N; i++) {
        cin >> vec[i];
        if (vec[i] > maxi) maxi = vec[i];
        a[vec[i]]++;
    }

    int ans = 0;
    for (int i = 0; i <= maxi; i += 2) {
        int cnt = (i > 0 ? a[i-1] : 0) + a[i] + (i < maxi ? a[i+1] : 0);
        if (ans < cnt) ans = cnt;
        
        if (i + 1 <= maxi) {
            cnt = (i > 0 ? a[i-1] : 0) + a[i+1] + (i + 2 <= maxi ? a[i+2] : 0);
            if (ans < cnt) ans = cnt;
        }
    }

    cout << ans << '\n';
    return 0;
}

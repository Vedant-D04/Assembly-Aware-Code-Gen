#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, C, K;
    cin >> N >> C >> K;
    vector<int> T(N);
    for (int &t : T) cin >> t;
    
    sort(T.begin(), T.end());
    
    int ans = 0, beg = 0, acc = C;
    
    for (int i = 0; i < N; ++i) {
        --acc;
        
        if (i == N - 1 || acc == 0 || T[i + 1] > T[beg] + K) {
            acc = C;
            ++ans;
            beg = i + 1;
        }
    }
    
    cout << ans << '\n';
    return 0;
}

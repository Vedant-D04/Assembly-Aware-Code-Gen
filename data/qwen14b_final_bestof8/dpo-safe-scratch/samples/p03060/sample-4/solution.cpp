#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> v(n), c(n);
    for(int i=0; i<n; ++i) cin >> v[i];
    for(int i=0; i<n; ++i) cin >> c[i];

    int ans = 0;
    for(int mask = 0; mask < (1<<n); ++mask){
        int x = 0, y = 0;
        for(int i=0; i<n; ++i){
            if(mask & (1<<i)){
                x += v[i];
                y += c[i];
            }
        }
        ans = max(ans, x-y);
    }

    cout << ans;
}

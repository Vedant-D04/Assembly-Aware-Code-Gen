#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, c, k;
    cin >> n >> c >> k;
    vector<int> t(n);
    for(int i = 0; i < n; ++i){
        cin >> t[i];
    }
    sort(t.begin(), t.end());
    int ans = 0;
    for(int i = 0, j = 0; i < n; ++i){
        if(i == n-1 || t[i] - t[j] > k){
            ans += (i-j)/c + ((i-j)%c != 0);
            j = i+1;
        }
    }
    cout << ans << '\n';
    return 0;
}

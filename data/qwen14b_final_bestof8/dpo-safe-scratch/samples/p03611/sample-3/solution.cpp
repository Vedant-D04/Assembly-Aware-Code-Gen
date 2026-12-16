#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x:a) cin >> x;
    sort(a.begin(), a.end());
    int ans = 0;
    for(int i = 0; i < n; ++i){
        int cnt = 1;
        for(int j = i + 1; j < n; ++j){
            if(a[j] - a[i] <= 2){
                ++cnt;
            }
            else{
                break;
            }
        }
        ans = max(ans, cnt);
    }
    cout << ans;
}

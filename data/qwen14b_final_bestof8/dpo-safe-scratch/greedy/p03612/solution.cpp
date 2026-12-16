#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> p(n+1);
    for(int i=1;i<=n;i++) cin >> p[i];
    int ans = 0;
    for(int i=1;i<=n;i++){
        if(p[i] == i){
            int j = i+1;
            while(j<=n && p[j] == j) j++;
            if(j > n) break;
            swap(p[i], p[j]);
            ans++;
        }
    }
    cout << ans;
}

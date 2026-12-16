#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<bool> foods(m+1,true);
    for(int i=0;i<n;i++){
        int k;
        cin >> k;
        vector<bool> likes(m+1,false);
        for(int j=0;j<k;j++){
            int f;
            cin >> f;
            likes[f] = true;
        }
        for(int j=1;j<=m;j++){
            foods[j] &= likes[j];
        }
    }
    int ans = accumulate(foods.begin(),foods.end(),0);
    cout << ans;
}

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    long long c,k;
    cin >> n >> c >> k;
    vector<long long> t(n);
    for(auto &x:t) cin >> x;
    sort(t.begin(),t.end());
    long long ans = 0;
    for(int i=0;i<n;){
        long long mx = t[i] + k;
        int j = i;
        while(j<n && t[j]<=mx){
            if(j-i+1==c){
                ++ans;
                i=j+1;
                break;
            }
            ++j;
        }
        if(i==j){
            ++ans;
            ++i;
        }
    }
    cout << ans;
}

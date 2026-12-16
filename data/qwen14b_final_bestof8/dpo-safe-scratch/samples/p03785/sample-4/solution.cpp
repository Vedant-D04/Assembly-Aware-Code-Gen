#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    long long c,k;
    cin >> n >> c >> k;
    
    vector<long long> t(n);
    for(int i=0;i<n;i++) cin >> t[i];
    sort(t.begin(),t.end());
    
    int ans = 1;
    for(int i=1,j=0;i<n;i++){
        if(t[i] - t[j] > k){
            ans++;
            j=i;
        }
        else if(i-j+1 == c){
            ans++;
            j=i+1;
        }
    }
    cout << ans;
}

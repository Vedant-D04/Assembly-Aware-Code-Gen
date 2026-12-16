#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,m;
    cin >> n >> m;
    
    vector<int> v(m+1, n);
    for(int i=0;i<n;i++){
        int k;
        cin >> k;
        while(k--){
            int x;
            cin >> x;
            v[x]--;
        }
    }
    
    int cnt = 0;
    for(int i=1;i<=m;i++){
        if(v[i]==0)cnt++;
    }
    cout << cnt;
}

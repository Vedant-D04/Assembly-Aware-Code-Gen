#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> p(n);
    for(int i=0;i<n;i++) cin >> p[i];
    int ans = 0;
    for(int i=0;i<n;i++){
        if(p[i] == i+1){
            continue;
        }
        int j = i;
        while(p[j] != i+1) j++;
        for(int k=j;k>i;k--){
            swap(p[k], p[k-1]);
            ans++;
        }
    }
    cout << ans;
}

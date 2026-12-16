#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    string s;
    cin >> s;
    int ans = 0;
    for(int i=0;i<n-2;i++){
        if(s[i]=='1' && s[i+1]=='0' && s[i+2]=='1'){
            ans++;
            s[i] = '0';
            s[i+2] = '0';
        }
    }
    cout << ans;
}

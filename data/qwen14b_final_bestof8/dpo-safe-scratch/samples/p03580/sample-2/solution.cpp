#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    string s;
    cin >> s;
    long long ans = 0;
    for(int i=1;i<n-1;i++){
        if(s[i]=='0' && s[i-1]=='1' && s[i+1]=='1'){
            s[i] = '1';
            s[i-1] = '0';
            s[i+1] = '0';
            ans++;
            i--;
        }
    }
    cout << ans << '\n';
}

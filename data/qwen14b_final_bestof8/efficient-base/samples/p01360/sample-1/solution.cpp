#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while(cin >> s){
        if(s == "#") break;
        int n = s.size();
        int ans = 0;
        char prev = '0';
        for(int i = 0; i < n; ++i){
            if(prev != '0' && s[i] == prev){
                ++ans;
            }
            prev = s[i];
        }
        cout << ans << "\n";
    }
}

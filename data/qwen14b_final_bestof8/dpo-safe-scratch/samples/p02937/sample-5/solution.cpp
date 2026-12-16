#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string s, t;
    cin >> s >> t;
    
    int m = s.size(), n = t.size();
    
    long long ans = 0;
    for(int j = 0, i = 0; i < n && j < m * 100000; ++j){
        if(s[j % m] == t[i]){
            ++i;
        }
        if(i == n){
            ans = j / m + 1;
            break;
        }
    }
    
    cout << (ans ? ans : -1) << "\n";
}

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    string s;
    cin >> s;
    vector<char> ans(n);
    ans[0] = 'S';
    for(int i = 1; i < n; ++i){
        if(s[i-1] == 'o'){
            ans[i] = ans[i-1];
        }
        else{
            ans[i] = (ans[i-1] == 'S' ? 'W' : 'S');
        }
    }
    if(s[n-1] == 'o' && ans[n-1] != ans[0]){
        cout << "-1\n";
    }
    else if(s[n-1] == 'x' && ans[n-1] == ans[0]){
        cout << "-1\n";
    }
    else{
        for(auto &c : ans) cout << c;
        cout << "\n";
    }
}

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    string s;
    cin >> s;
    
    vector<char> ans(n, ' ');
    ans[0] = 'S';
    
    for(int i = 1; i < n; ++i){
        char expected = (s[i-1] == 'o') ? ans[i-1] : (ans[i-1] == 'S' ? 'W' : 'S');
        if(ans[0] == 'S'){
            if(expected == 'S'){
                ans[i] = (s[i] == 'o') ? 'S' : 'W';
            }else{
                ans[i] = (s[i] == 'o') ? 'W' : 'S';
            }
        }else{
            if(expected == 'S'){
                ans[i] = (s[i] == 'o') ? 'W' : 'S';
            }else{
                ans[i] = (s[i] == 'o') ? 'S' : 'W';
            }
        }
    }
    
    // Check consistency
    for(int i = 0; i < n; ++i){
        char left = ans[(i-1+n)%n];
        char right = ans[(i+1)%n];
        char expected = (s[i] == 'o') ? (left == right ? 'S' : 'W') : (left == right ? 'W' : 'S');
        if(ans[i] != expected){
            cout << "-1\n";
            return 0;
        }
    }
    
    for(char c : ans){
        cout << c;
    }
    cout << "\n";
    
    return 0;
}

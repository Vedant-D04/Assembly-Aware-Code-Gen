#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string s;
    while(cin >> s){
        if(s == "#") break;
        
        int ans = 0;
        char last = ' ';
        for(char c : s){
            if(last == c){
                ans++;
            }
            last = c;
        }
        cout << ans << "\n";
    }
}

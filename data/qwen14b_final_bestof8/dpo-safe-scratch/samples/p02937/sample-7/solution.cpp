#include <iostream>
#include <string>
using namespace std;

int main(){
    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size();
    long long ans = -1;
    for(int j = 0, i = 0; i < n && j < m; ++i){
        if(s[i] == t[j]){
            ++j;
            if(j == m){
                ans = i + 1;
                break;
            }
        }
    }
    if(ans == -1) cout << -1;
    else{
        ans = (ans - 1) / m + 1;
        cout << ans * m;
    }
}

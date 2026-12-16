#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    cin >> s;
    ll ans =0;
    ll tmplength=0;
    for (ll i = 0; i < s.size(); i++)
    {
        if(s[i] != 'A' && s[i] != 'C' && s[i] != 'G' && s[i] != 'T'){
            ans = max(ans, tmplength);
            tmplength = 0;
        } else {
            tmplength++;
        }
    }
    ans = max(ans, tmplength);
    cout << ans << '\n';
    return 0;
}

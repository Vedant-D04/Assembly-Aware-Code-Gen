#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    ll n = s.size(), m = t.size();
    ll pos = 0;
    ll ans = 0;

    for(ll i = 0; i < m; ++i){
        bool found = false;
        while(pos < n){
            if(s[pos] == t[i]){
                ++pos;
                found = true;
                break;
            }
            ++pos;
        }
        if(!found){
            cout << "-1\n";
            return 0;
        }
        ans += pos;
        pos %= n;
    }

    cout << ans << "\n";
    return 0;
}

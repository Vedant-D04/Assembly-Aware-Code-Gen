#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    string s,t;
    cin >> s >> t;
    ll l = (ll)n*m/gcd(n,m);
    vector<int> pos_s(l, 0);
    vector<int> pos_t(l, 0);
    for(int i=0;i<n;i++){
        pos_s[i*(l/n)] = i;
    }
    for(int i=0;i<m;i++){
        pos_t[i*(l/m)] = i;
    }
    bool possible = true;
    for(int i=0;i<l && possible;i++){
        if(pos_s[i]!=pos_t[i]){
            possible = false;
        }
    }
    if(possible){
        cout << l;
    }else{
        cout << -1;
    }
    cout << "\n";
}

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n;
    vector<ll> a(n);
    for(auto &x: a) cin >> x;
    cin >> m;
    vector<ll> b(m);
    for(auto &x: b) cin >> x;

    int i = 0, j = 0;
    while(i < n && j < m){
        if(a[i] == b[j]) i++, j++;
        else if(a[i] < b[j]) cout << a[i++] << '\n';
        else j++;
    }
    while(i < n) cout << a[i++] << '\n';

    return 0;
}

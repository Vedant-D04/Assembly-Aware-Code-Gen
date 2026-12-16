#include <bits/stdc++.h>
using namespace std;

string s, t;
int n, m;

bool check(int l) {
    if(l % n != 0 || l % m != 0) return false;
    vector<char> tmp1(n), tmp2(m);
    for(int i = 0; i < n; i++) tmp1[i] = s[i];
    for(int i = 0; i < m; i++) tmp2[i] = t[i];
    for(int i = 0; i < l; i++) {
        int idx1 = i / (l / n), idx2 = i / (l / m);
        if(idx1 < n && idx2 < m) {
            if(tmp1[idx1] != tmp2[idx2]) return false;
        }
    }
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m >> s >> t;
    int l = lcm(n, m);
    if(!check(l)) cout << -1 << "\n";
    else cout << l << "\n";
    return 0;
}

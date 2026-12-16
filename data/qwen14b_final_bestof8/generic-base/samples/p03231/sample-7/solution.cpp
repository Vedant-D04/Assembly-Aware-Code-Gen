#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    string s,t;
    cin >> s >> t;
    int lcm = n * m / __gcd(n, m);
    vector<int> idx_s(lcm), idx_t(lcm);
    for(int i=0;i<lcm;i++){
        idx_s[i] = i % n;
        idx_t[i] = i % m;
    }
    string x(lcm, ' ');
    bool possible = true;
    for(int i=0;i<n;i++){
        for(int j=0;j<lcm/n;j++){
            if(s[i] != x[idx_s[j*n+i]]){
                if(x[idx_s[j*n+i]] == ' '){
                    x[idx_s[j*n+i]] = s[i];
                } else {
                    possible = false;
                    break;
                }
            }
        }
        if(!possible) break;
    }
    if(!possible){
        cout << -1;
        return 0;
    }
    for(int i=0;i<m;i++){
        for(int j=0;j<lcm/m;j++){
            if(t[i] != x[idx_t[j*m+i]]){
                if(x[idx_t[j*m+i]] == ' '){
                    x[idx_t[j*m+i]] = t[i];
                } else {
                    possible = false;
                    break;
                }
            }
        }
        if(!possible) break;
    }
    if(!possible){
        cout << -1;
    } else {
        cout << lcm;
    }
}

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    string s,t;
    cin >> s >> t;
    int len = lcm(n,m);
    vector<int> pos_s(len),pos_t(len);
    for(int i=0;i<len;i++){
        pos_s[i] = i % n;
        pos_t[i] = i % m;
    }
    sort(pos_s.begin(),pos_s.end());
    sort(pos_t.begin(),pos_t.end());
    bool ok = true;
    for(int i=0;i<n;i++){
        if(s[i] != s[pos_s[i]]){
            ok = false;
            break;
        }
    }
    for(int i=0;i<m;i++){
        if(t[i] != t[pos_t[i]]){
            ok = false;
            break;
        }
    }
    if(ok){
        cout << len;
    }else{
        cout << -1;
    }
}

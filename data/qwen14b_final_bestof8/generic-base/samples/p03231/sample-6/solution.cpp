#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    string s,t;
    cin>>n>>m>>s>>t;
    int l = lcm(n,m);
    vector<int> pos_n(l/n), pos_m(l/m);
    for(int i=0;i<n;i++) pos_n[i] = i * (l/n);
    for(int i=0;i<m;i++) pos_m[i] = i * (l/m);
    vector<char> str(l);
    bool possible = true;
    for(int i=0;i<n;i++){
        if(str[pos_n[i]]==0){
            str[pos_n[i]] = s[i];
        }else if(str[pos_n[i]]!=s[i]){
            possible = false;
            break;
        }
    }
    for(int i=0;i<m;i++){
        if(str[pos_m[i]]==0){
            str[pos_m[i]] = t[i];
        }else if(str[pos_m[i]]!=t[i]){
            possible = false;
            break;
        }
    }
    if(possible) cout<<l;
    else cout<<-1;
}

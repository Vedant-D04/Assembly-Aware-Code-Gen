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
    vector<char> good(len,' ');
    
    bool possible = true;
    for(int i=0;i<n;i++){
        int pos = i * (len / n);
        if(good[pos] == ' '){
            good[pos] = s[i];
        }else if(good[pos] != s[i]){
            possible = false;
            break;
        }
    }
    
    for(int i=0;i<m && possible;i++){
        int pos = i * (len / m);
        if(good[pos] == ' '){
            good[pos] = t[i];
        }else if(good[pos] != t[i]){
            possible = false;
            break;
        }
    }
    
    if(!possible || find(good.begin(),good.end(),' ') != good.end()){
        cout << -1;
    }else{
        cout << len;
    }
}

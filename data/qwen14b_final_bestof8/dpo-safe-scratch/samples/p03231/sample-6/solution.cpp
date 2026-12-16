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
    if(len > 1e5*n || len > 1e5*m){
        cout << "-1\n";
        return 0;
    }
    string x(len,' ');
    bool valid=true;
    for(int i=0;i<n;i++){
        for(int j=i;j<len;j+=n){
            x[j] = s[i];
        }
    }
    for(int i=0;i<m;i++){
        for(int j=i;j<len;j+=m){
            if(x[j]!=t[i]){
                valid=false;
                break;
            }
        }
    }
    if(valid){
        cout << len << "\n";
    }else{
        cout << "-1\n";
    }
}

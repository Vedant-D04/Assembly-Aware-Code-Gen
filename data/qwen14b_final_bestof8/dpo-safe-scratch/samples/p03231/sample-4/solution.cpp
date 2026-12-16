#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    string s,t;
    cin >> s >> t;
    int g = __gcd(n,m);
    int len = n * m / g;
    for(int i=0;i<len;i++){
        if(i % n == 0){
            if(s[i/n] != t[i/m]){
                cout << -1;
                return 0;
            }
        }
    }
    cout << len;
}

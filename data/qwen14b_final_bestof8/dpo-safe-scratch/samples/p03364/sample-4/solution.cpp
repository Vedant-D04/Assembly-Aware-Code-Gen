#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<string> s(n);
    for(auto &x:s){
        cin >> x;
    }
    int ans = 0;
    for(int a=0; a<n; ++a){
        for(int b=0; b<n; ++b){
            bool ok = true;
            for(int i=0; i<n; ++i){
                for(int j=0; j<n; ++j){
                    if(s[(i+a)%n][(j+b)%n] != s[(j+a)%n][(i+b)%n]){
                        ok = false;
                        break;
                    }
                }
                if(!ok)break;
            }
            ans += ok;
        }
    }
    cout << ans;
}

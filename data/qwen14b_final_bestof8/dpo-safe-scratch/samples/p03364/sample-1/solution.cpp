#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<string> grid(n);
    for(auto &s: grid){
        cin >> s;
    }
    
    int ans = 0;
    for(int a = 0; a < n; ++a){
        for(int b = 0; b < n; ++b){
            bool flag = true;
            for(int i = 0; i < n; ++i){
                for(int j = 0; j < n; ++j){
                    if(grid[(i+a)%n][(j+b)%n] != grid[(j+a)%n][(i+b)%n]){
                        flag = false;
                        break;
                    }
                }
                if(!flag){
                    break;
                }
            }
            if(flag){
                ++ans;
            }
        }
    }
    
    cout << ans;
    
    return 0;
}

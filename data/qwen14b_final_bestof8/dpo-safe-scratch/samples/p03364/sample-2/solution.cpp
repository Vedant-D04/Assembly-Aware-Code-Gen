#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<vector<char>> s(n, vector<char>(n));
    for(int i=0; i<n; i++) for(int j=0; j<n; j++) cin >> s[i][j];
    int ans = 0;
    for(int a=0; a<n; a++){
        for(int b=0; b<n; b++){
            bool good = true;
            for(int i=0; i<n; i++){
                for(int j=0; j<n; j++){
                    if(s[(i+a)%n][(j+b)%n] != s[(j+b)%n][(i+a)%n]){
                        good = false;
                        break;
                    }
                }
                if(!good) break;
            }
            if(good) ans++;
        }
    }
    cout << ans;
}

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<vector<char>> s(n, vector<char>(n));
    for(int i = 0; i < n; ++i){
        string line;
        cin >> line;
        for(int j = 0; j < n; ++j){
            s[i][j] = line[j];
        }
    }
    int ans = 0;
    for(int a = 0; a < n; ++a){
        for(int b = 0; b < n; ++b){
            bool good = true;
            for(int i = 0; i < n; ++i){
                for(int j = 0; j < n; ++j){
                    if(s[(i+a)%n][(j+b)%n] != s[(j+a)%n][(i+b)%n]){
                        good = false;
                        break;
                    }
                }
                if(!good) break;
            }
            if(good) ans++;
        }
    }
    cout << ans << '\n';
}

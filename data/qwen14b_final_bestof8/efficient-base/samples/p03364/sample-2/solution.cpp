#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    char board[300][300];
    for(int i = 0; i < n; ++i){
        for(int j = 0; j < n; ++j){
            cin >> board[i][j];
        }
    }
    int ans = 0;
    for(int a = 0; a < n; ++a){
        for(int b = 0; b < n; ++b){
            bool good = true;
            for(int i = 0; i < n; ++i){
                for(int j = 0; j < n; ++j){
                    if(board[(i+a)%n][(j+b)%n] != board[(j+a)%n][(i+b)%n]){
                        good = false;
                        break;
                    }
                }
                if(!good) break;
            }
            if(good) ++ans;
        }
    }
    cout << ans << '\n';
    return 0;
}

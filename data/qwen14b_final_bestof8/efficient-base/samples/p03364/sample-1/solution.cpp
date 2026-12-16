#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    char board[300][300];
    for(int i = 0; i < N; ++i){
        for(int j = 0; j < N; ++j){
            cin >> board[i][j];
        }
    }
    
    int ans = 0;
    for(int A = 0; A < N; ++A){
        for(int B = 0; B < N; ++B){
            bool is_good = true;
            for(int i = 0; i < N; ++i){
                for(int j = 0; j < N; ++j){
                    if(board[(i+A)%N][(j+B)%N] != board[(j+A)%N][(i+B)%N]){
                        is_good = false;
                        break;
                    }
                }
                if(!is_good) break;
            }
            if(is_good) ++ans;
        }
    }
    
    cout << ans << '\n';
    return 0;
}

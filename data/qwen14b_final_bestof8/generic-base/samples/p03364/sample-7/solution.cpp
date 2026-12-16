#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<vector<char>> board(n, vector<char>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin >> board[i][j];
        }
    }
    int ans = 0;
    for(int a=0;a<n;a++){
        for(int b=0;b<n;b++){
            bool good = true;
            for(int i=0;i<n;i++){
                for(int j=0;j<n;j++){
                    if(board[(i+a)%n][(j+b)%n] != board[(j+a)%n][(i+b)%n]){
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
    return 0;
}

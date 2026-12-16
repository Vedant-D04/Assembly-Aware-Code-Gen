#include <bits/stdc++.h>
using namespace std;

// Directions for L, R, U, D
const int dx[] = {0, 0, -1, 1};
const int dy[] = {-1, 1, 0, 0};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Convert characters to indices
    vector<int> SS(N), TT(N);
    for(int i=0;i<N;++i){
        if(S[i] == 'L') SS[i] = 0;
        else if(S[i] == 'R') SS[i] = 1;
        else if(S[i] == 'U') SS[i] = 2;
        else SS[i] = 3;

        if(T[i] == 'L') TT[i] = 0;
        else if(T[i] == 'R') TT[i] = 1;
        else if(T[i] == 'U') TT[i] = 2;
        else TT[i] = 3;
    }

    // Dynamic programming table
    vector<vector<vector<bool>>> dp(N+1, vector<vector<bool>>(H+2, vector<bool>(W+2, false)));
    dp[0][sr][sc] = true;

    for(int t=0;t<N;++t){
        for(int r=1;r<=H;++r){
            for(int c=1;c<=W;++c){
                if(dp[t][r][c]){
                    // Takahashi's turn
                    for(int k=0;k<4;++k){
                        int nr = r + dx[k];
                        int nc = c + dy[k];
                        if(nr >= 1 && nr <= H && nc >= 1 && nc <= W){
                            dp[t+1][nr][nc] = true;
                        }
                    }
                    // Aoki's turn
                    for(int k=0;k<4;++k){
                        int nr = r + dx[k];
                        int nc = c + dy[k];
                        if(nr >= 1 && nr <= H && nc >= 1 && nc <= W){
                            dp[t+1][nr][nc] = true;
                        }
                    }
                }
            }
        }
    }

    bool ans = false;
    for(int r=1;r<=H;++r){
        for(int c=1;c<=W;++c){
            if(dp[N][r][c]) ans = true;
        }
    }

    if(ans) cout << "YES";
    else cout << "NO";
    return 0;
}

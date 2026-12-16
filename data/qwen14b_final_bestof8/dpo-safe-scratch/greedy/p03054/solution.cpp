#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;
    vector<vector<int>> dp(N+1, vector<int>(4, -1));
    dp[0][0] = sr;
    dp[0][1] = sc;
    for(int i=0;i<N;i++){
        int tr = dp[i][0];
        int tc = dp[i][1];
        if(tr == -1 || tc == -1){
            break;
        }
        int nr = tr, nc = tc;
        if(S[i] == 'U'){
            nr--;
        }else if(S[i] == 'D'){
            nr++;
        }else if(S[i] == 'L'){
            nc--;
        }else{
            nc++;
        }
        if(nr < 1 || nr > H || nc < 1 || nc > W){
            dp[i+1][0] = -1;
            dp[i+1][1] = -1;
        }else{
            dp[i+1][0] = nr;
            dp[i+1][1] = nc;
        }
        nr = dp[i][0];
        nc = dp[i][1];
        if(T[i] == 'U'){
            nr--;
        }else if(T[i] == 'D'){
            nr++;
        }else if(T[i] == 'L'){
            nc--;
        }else{
            nc++;
        }
        if(nr < 1 || nr > H || nc < 1 || nc > W){
            dp[i+1][0] = -1;
            dp[i+1][1] = -1;
        }else{
            if(dp[i+1][0] == -1){
                dp[i+1][0] = nr;
                dp[i+1][1] = nc;
            }else if(dp[i+1][0] != nr || dp[i+1][1] != nc){
                dp[i+1][0] = -1;
                dp[i+1][1] = -1;
            }
        }
    }
    if(dp[N][0] == -1 || dp[N][1] == -1){
        cout << "NO\n";
    }else{
        cout << "YES\n";
    }
}

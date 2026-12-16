#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;
    
    vector<vector<int>> grid(R+1, vector<int>(C+1, -1));
    
    vector<long long> row_diff(R+1, 0);
    vector<long long> col_diff(C+1, 0);
    
    for(int i=0; i<N; ++i){
        int r, c;
        long long a;
        cin >> r >> c >> a;
        grid[r][c] = a;
        
        if(r-1 >= 1 && grid[r-1][c] != -1){
            row_diff[r] += a - grid[r-1][c];
        }
        if(c-1 >= 1 && grid[r][c-1] != -1){
            col_diff[c] += a - grid[r][c-1];
        }
        if(r+1 <= R && grid[r+1][c] != -1){
            row_diff[r+1] -= a - grid[r+1][c];
        }
        if(c+1 <= C && grid[r][c+1] != -1){
            col_diff[c+1] -= a - grid[r][c+1];
        }
    }
    
    for(int r=1; r<=R; ++r){
        for(int c=1; c<=C; ++c){
            if(grid[r][c] == -1){
                if(row_diff[r] + col_diff[c] != 0){
                    cout << "No\n";
                    return 0;
                }
            } else {
                if(row_diff[r] != 0 || col_diff[c] != 0){
                    cout << "No\n";
                    return 0;
                }
            }
        }
    }
    
    cout << "Yes\n";
    return 0;
}

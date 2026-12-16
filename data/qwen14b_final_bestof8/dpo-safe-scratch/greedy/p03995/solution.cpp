#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int R,C;
    cin >> R >> C;
    int N;
    cin >> N;
    vector<vector<ll>> grid(R+1,vector<ll>(C+1,-1));
    for(int i=0;i<N;i++){
        int r,c;
        ll a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }
    for(int i=1;i<=R;i++){
        for(int j=1;j<=C;j++){
            if(grid[i][j] == -1){
                if(i%2==1 && j%2==1){
                    grid[i][j] = grid[i-1][j-1];
                }else if(i%2==1 && j%2==0){
                    grid[i][j] = grid[i-1][j+1];
                }else if(i%2==0 && j%2==1){
                    grid[i][j] = grid[i+1][j-1];
                }else{
                    grid[i][j] = grid[i+1][j+1];
                }
            }
        }
    }
    for(int i=1;i<=R-1;i++){
        for(int j=1;j<=C-1;j++){
            if(grid[i][j]+grid[i+1][j+1] != grid[i][j+1]+grid[i+1][j]){
                cout << "No\n";
                return 0;
            }
        }
    }
    for(int i=1;i<=R;i++){
        for(int j=1;j<=C;j++){
            if(grid[i][j] < 0){
                cout << "No\n";
                return 0;
            }
        }
    }
    cout << "Yes\n";
}

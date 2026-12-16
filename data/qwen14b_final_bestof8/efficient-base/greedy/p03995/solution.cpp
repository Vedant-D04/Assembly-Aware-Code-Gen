#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;

    vector<vector<ll>> grid(R+1, vector<ll>(C+1, LLONG_MIN));
    for(int i=0;i<N;i++){
        int r, c;
        ll a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }

    for(int r=1;r<=R;r++){
        for(int c=1;c<=C;c++){
            if(grid[r][c] == LLONG_MIN){
                ll sum = grid[r-1][c-1] + grid[r+1][c+1];
                ll diff = grid[r-1][c+1] + grid[r+1][c-1];
                if(sum == LLONG_MIN && diff == LLONG_MIN){
                    grid[r][c] = 0;
                } else if(sum == LLONG_MIN){
                    grid[r][c] = diff - grid[r-1][c+1];
                } else if(diff == LLONG_MIN){
                    grid[r][c] = sum - grid[r-1][c-1];
                } else {
                    if(sum != diff){
                        cout << "No\n";
                        return 0;
                    }
                    grid[r][c] = (sum - grid[r-1][c-1]) / 2;
                }
                if(grid[r][c] < 0){
                    cout << "No\n";
                    return 0;
                }
            }
        }
    }

    for(int r=1;r<=R-1;r++){
        for(int c=1;c<=C-1;c++){
            ll sum1 = grid[r][c] + grid[r+1][c+1];
            ll sum2 = grid[r][c+1] + grid[r+1][c];
            if(sum1 != sum2){
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}

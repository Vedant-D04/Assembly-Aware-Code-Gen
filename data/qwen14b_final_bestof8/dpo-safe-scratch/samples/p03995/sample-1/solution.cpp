#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int R, C, N;
    cin >> R >> C >> N;
    vector<vector<ll>> grid(R+1, vector<ll>(C+1, -1));
    for(int i=0;i<N;i++){
        int r, c;
        ll a;
        cin >> r >> c >> a;
        grid[r][c] = a;
    }
    
    vector<vector<ll>> equations;
    vector<ll> constants;
    
    // Create equations based on the 2x2 subgrids
    for(int r=1;r<=R-1;r++){
        for(int c=1;c<=C-1;c++){
            if(grid[r][c] != -1){
                if(grid[r+1][c] == -1 && grid[r][c+1] == -1 && grid[r+1][c+1] == -1){
                    equations.push_back({1, 1, -1, -1});
                    constants.push_back(grid[r][c]);
                } else if(grid[r+1][c] != -1 && grid[r][c+1] == -1 && grid[r+1][c+1] == -1){
                    equations.push_back({1, 0, -1, -1});
                    constants.push_back(grid[r][c] - grid[r+1][c]);
                } else if(grid[r+1][c] == -1 && grid[r][c+1] != -1 && grid[r+1][c+1] == -1){
                    equations.push_back({0, 1, -1, -1});
                    constants.push_back(grid[r][c] - grid[r][c+1]);
                } else if(grid[r+1][c] == -1 && grid[r][c+1] == -1 && grid[r+1][c+1] != -1){
                    equations.push_back({0, 0, -1, -1});
                    constants.push_back(grid[r][c] - grid[r+1][c+1]);
                } else if(grid[r+1][c] != -1 && grid[r][c+1] != -1 && grid[r+1][c+1] == -1){
                    equations.push_back({1, 1, 0, -1});
                    constants.push_back(grid[r][c] - grid[r+1][c] - grid[r][c+1]);
                } else if(grid[r+1][c] != -1 && grid[r][c+1] == -1 && grid[r+1][c+1] != -1){
                    equations.push_back({1, 0, 0, -1});
                    constants.push_back(grid[r][c] - grid[r+1][c] - grid[r+1][c+1]);
                } else if(grid[r+1][c] == -1 && grid[r][c+1] != -1 && grid[r+1][c+1] != -1){
                    equations.push_back({0, 1, 0, -1});
                    constants.push_back(grid[r][c] - grid[r][c+1] - grid[r+1][c+1]);
                } else if(grid[r+1][c] != -1 && grid[r][c+1] != -1 && grid[r+1][c+1] != -1){
                    equations.push_back({1, 1, 0, 0});
                    constants.push_back(grid[r][c] - grid[r+1][c] - grid[r][c+1] + grid[r+1][c+1]);
                }
            }
        }
    }
    
    // Solve the system of linear equations
    // We will use Gaussian elimination to check if the system has a solution
    int n = equations.size();
    vector<vector<ll>> augmented(n, vector<ll>(4 + 1, 0));
    for(int i=0;i<n;i++){
        for(int j=0;j<4;j++){
            augmented[i][j] = equations[i][j];
        }
        augmented[i][4] = constants[i];
    }
    
    for(int i=0;i<n;i++){
        // Find the pivot
        int pivot = i;
        for(int j=i+1;j<n;j++){
            if(abs(augmented[j][i]) > abs(augmented[pivot][i])){
                pivot = j;
            }
        }
        
        // Swap rows
        if(pivot != i){
            swap(augmented[i], augmented[pivot]);
        }
        
        // Normalize the row
        ll factor = augmented[i][i];
        if(factor == 0){
            // If we encounter a zero pivot, the system is inconsistent
            cout << "No\n";
            return 0;
        }
        for(int j=0;j<=4;j++){
            augmented[i][j] /= factor;
        }
        
        // Eliminate other rows
        for(int j=0;j<n;j++){
            if(j != i){
                ll factor = augmented[j][i];
                for(int k=0;k<=4;k++){
                    augmented[j][k] -= factor * augmented[i][k];
                }
            }
        }
    }
    
    // Check if the system has a solution
    for(int i=0;i<n;i++){
        if(augmented[i][4] != 0){
            cout << "No\n";
            return 0;
        }
    }
    
    // Check if all variables are non-negative
    for(int r=1;r<=R;r++){
        for(int c=1;c<=C;c++){
            if(grid[r][c] == -1){
                grid[r][c] = 0; // Assign a default value if not assigned
            }
        }
    }
    
    // Check if all values are non-negative
    for(int r=1;r<=R;r++){
        for(int c=1;c<=C;c++){
            if(grid[r][c] < 0){
                cout << "No\n";
                return 0;
            }
        }
    }
    
    cout << "Yes\n";
    return 0;
}

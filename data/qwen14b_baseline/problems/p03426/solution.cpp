#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int H, W, D;
    cin >> H >> W >> D;
    
    vector<vector<int>> grid(H, vector<int>(W));
    map<int, pair<int, int>> pos_map;
    
    for(int i = 0; i < H; ++i){
        for(int j = 0; j < W; ++j){
            cin >> grid[i][j];
            pos_map[grid[i][j]] = {i, j};
        }
    }
    
    int Q;
    cin >> Q;
    
    while(Q--){
        int L, R;
        cin >> L >> R;
        
        long long total_magic_points = 0;
        int current = L;
        
        while(current + D <= R){
            auto [ci, cj] = pos_map[current];
            auto [ni, nj] = pos_map[current + D];
            
            total_magic_points += abs(ni - ci) + abs(nj - cj);
            
            current += D;
        }
        
        cout << total_magic_points << "\n";
    }
    
    return 0;
}

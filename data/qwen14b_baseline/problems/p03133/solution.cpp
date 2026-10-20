#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> grid(N, vector<int>(M));
    for(int i = 0; i < N; ++i){
        for(int j = 0; j < M; ++j){
            cin >> grid[i][j];
        }
    }
    
    vector<int> row_xor(N, 0);
    vector<int> col_xor(M, 0);
    
    for(int i = 0; i < N; ++i){
        for(int j = 0; j < M; ++j){
            row_xor[i] ^= grid[i][j];
            col_xor[j] ^= grid[i][j];
        }
    }
    
    long long total_pairs = (1LL << (N + M)) - 1;
    long long odd_sum_pairs = 0;
    
    for(int mask_row = 0; mask_row < (1 << N); ++mask_row){
        for(int mask_col = 0; mask_col < (1 << M); ++mask_col){
            int sum = 0;
            for(int i = 0; i < N; ++i){
                if(mask_row & (1 << i)){
                    sum ^= row_xor[i];
                }
            }
            for(int j = 0; j < M; ++j){
                if(mask_col & (1 << j)){
                    sum ^= col_xor[j];
                }
            }
            if(sum % 2 == 1){
                odd_sum_pairs++;
            }
        }
    }
    
    cout << odd_sum_pairs % MOD << "\n";
    
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<vector<int>> F(N, vector<int>(10));
    for(int i = 0; i < N; ++i){
        for(int j = 0; j < 10; ++j){
            cin >> F[i][j];
        }
    }
    
    vector<vector<int>> P(N, vector<int>(11));
    for(int i = 0; i < N; ++i){
        for(int j = 0; j <= 10; ++j){
            cin >> P[i][j];
        }
    }
    
    int max_profit = INT_MIN;
    
    // Iterate over all possible opening schedules for Joisino's shop
    for(int mask = 1; mask < (1 << 10); ++mask){
        int profit = 0;
        for(int i = 0; i < N; ++i){
            int overlap = 0;
            for(int j = 0; j < 10; ++j){
                if(mask & (1 << j) && F[i][j]){
                    ++overlap;
                }
            }
            profit += P[i][overlap];
        }
        max_profit = max(max_profit, profit);
    }
    
    cout << max_profit << "\n";
    
    return 0;
}

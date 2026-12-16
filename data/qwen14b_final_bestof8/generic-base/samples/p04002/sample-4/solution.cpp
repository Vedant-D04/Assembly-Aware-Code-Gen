#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll H, W, N;
    cin >> H >> W >> N;
    
    vector<pair<ll, ll>> painted(N);
    for(auto& p : painted){
        cin >> p.first >> p.second;
    }
    
    // Sort the painted cells
    sort(painted.begin(), painted.end());
    
    // Count the number of black cells in each row
    vector<ll> row_count(H + 1, 0);
    for(const auto& p : painted){
        row_count[p.first]++;
    }
    
    // Compute prefix sums for row counts
    vector<ll> row_prefix(H + 2, 0);
    for(ll i = 1; i <= H; ++i){
        row_prefix[i] = row_prefix[i - 1] + row_count[i];
    }
    
    // Count the number of black cells in each column
    vector<ll> col_count(W + 1, 0);
    for(const auto& p : painted){
        col_count[p.second]++;
    }
    
    // Compute prefix sums for column counts
    vector<ll> col_prefix(W + 2, 0);
    for(ll i = 1; i <= W; ++i){
        col_prefix[i] = col_prefix[i - 1] + col_count[i];
    }
    
    // Count the number of 3x3 subrectangles with exactly j black cells
    vector<ll> result(10, 0);
    
    for(ll i = 1; i + 2 <= H; ++i){
        for(ll j = 1; j + 2 <= W; ++j){
            ll total_black = 0;
            
            // Calculate the number of black cells in the 3x3 subrectangle
            total_black = (row_prefix[i + 2] - row_prefix[i - 1]) +
                           (row_prefix[i + 1] - row_prefix[i - 1]) +
                           (row_prefix[i] - row_prefix[i - 1]);
            
            // Adjust for the overlapping cells
            total_black -= (col_prefix[j + 2] - col_prefix[j - 1]) -
                          (col_prefix[j + 1] - col_prefix[j - 1]) -
                          (col_prefix[j] - col_prefix[j - 1]);
            
            // Count the number of black cells in the 3x3 subrectangle
            total_black += (col_prefix[j + 2] - col_prefix[j + 1]) * 3 +
                          (col_prefix[j + 1] - col_prefix[j]) * 3;
            
            // Adjust for the overlapping cells again
            total_black -= (col_prefix[j + 2] - col_prefix[j + 1]) +
                          (col_prefix[j + 1] - col_prefix[j]);
            
            // Increment the result for the current number of black cells
            if(total_black >= 0 && total_black <= 9){
                result[total_black]++;
            }
        }
    }
    
    // Output the results
    for(ll j = 0; j < 10; ++j){
        cout << result[j] << "\n";
    }
    
    return 0;
}

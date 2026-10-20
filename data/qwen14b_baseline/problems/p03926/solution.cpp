#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    vector<ll> A(N-1);
    for(int i = 0; i < N-1; ++i){
        cin >> A[i];
    }
    
    int M;
    cin >> M;
    vector<ll> X(M);
    for(int i = 0; i < M; ++i){
        cin >> X[i];
    }
    
    // Calculate prefix sums
    vector<ll> prefix_sum(N);
    prefix_sum[0] = A[0];
    for(int i = 1; i < N-1; ++i){
        prefix_sum[i] = prefix_sum[i-1] + A[i];
    }
    
    // Calculate suffix sums
    vector<ll> suffix_sum(N);
    suffix_sum[N-2] = A[N-2];
    for(int i = N-3; i >= 0; --i){
        suffix_sum[i] = suffix_sum[i+1] + A[i];
    }
    
    // Process each X
    for(int i = 0; i < M; ++i){
        ll x = X[i];
        
        // Find the optimal position for Snuke
        int snuke_pos = 0;
        while(snuke_pos < N-1 && A[snuke_pos] <= x){
            ++snuke_pos;
        }
        
        // Find the optimal position for Rng
        int rng_pos = N-1;
        while(rng_pos > 0 && A[rng_pos-1] <= x){
            --rng_pos;
        }
        
        // Calculate scores
        ll snuke_score = prefix_sum[snuke_pos] + x;
        ll rng_score = suffix_sum[rng_pos];
        
        // Output the difference
        cout << snuke_score - rng_score << "\n";
    }
    
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int main(){
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x : X) cin >> x;
    
    sort(X.begin(), X.end());
    
    long long ans = 0;
    
    // First, let's consider going counter-clockwise initially.
    // Start from 0, walk counter-clockwise to the first tree.
    ans = max(ans, X[0]);
    
    // Now, we consider alternating directions.
    // After burning the first tree at X[0], we can either go to the next tree in the same direction or switch direction.
    // We need to maximize the distance walked.
    // For each tree, calculate the distance if we continue in the current direction or switch direction.
    for(int i=0; i<N-1; i++){
        // Distance if we continue counter-clockwise
        long long continue_counter_clockwise = X[i+1] - X[i];
        // Distance if we switch to clockwise after burning the current tree
        long long switch_to_clockwise = X[i] + L - X[N-1];
        
        // Choose the maximum of the two options
        ans = max(ans, ans + max(continue_counter_clockwise, switch_to_clockwise));
    }
    
    // Finally, we can also consider starting by going clockwise initially.
    // Start from L, walk clockwise to the first tree.
    ans = max(ans, L - X[N-1]);
    
    // Now, we again consider alternating directions.
    for(int i=N-1; i>0; i--){
        // Distance if we continue clockwise
        long long continue_clockwise = X[i] - X[i-1];
        // Distance if we switch to counter-clockwise after burning the current tree
        long long switch_to_counter_clockwise = X[0] + L - X[i];
        
        ans = max(ans, ans + max(continue_clockwise, switch_to_counter_clockwise));
    }
    
    cout << ans;
}

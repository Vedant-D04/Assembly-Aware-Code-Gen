#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    long long E, T;
    cin >> N >> E >> T;
    
    vector<long long> x(N);
    for(auto &xi : x) cin >> xi;
    
    long long ans = 0;
    long long current_pos = 0;
    
    for(int i = 0; i < N; ++i){
        // Move to the bear's position
        ans += abs(x[i] - current_pos);
        current_pos = x[i];
        
        // Wait for the coin
        ans += T;
        
        // Collect the coin
        current_pos = x[i];
    }
    
    // Move to the exit
    ans += abs(E - current_pos);
    
    cout << ans << '\n';
    
    return 0;
}

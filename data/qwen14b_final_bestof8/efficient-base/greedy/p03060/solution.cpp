#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    
    vector<int> V(N), C(N);
    for(int &v : V) cin >> v;
    for(int &c : C) cin >> c;
    
    const int INF = 1e9;
    vector<int> dp(1<<N, -INF);
    dp[0] = 0;
    
    for(int mask = 0; mask < (1<<N); ++mask){
        for(int i = 0; i < N; ++i){
            if(mask & (1<<i)){
                dp[mask] = max(dp[mask], dp[mask ^ (1<<i)] + V[i] - C[i]);
            }
        }
    }
    
    cout << *max_element(dp.begin(), dp.end()) << '\n';
    
    return 0;
}

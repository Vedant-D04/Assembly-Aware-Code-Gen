#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    ll E, T;
    cin >> N >> E >> T;
    
    vector<ll> x(N);
    for(int i = 0; i < N; ++i){
        cin >> x[i];
    }
    
    ll total_time = 0;
    for(int i = 0; i < N; ++i){
        // Move to the i-th bear
        total_time += abs(x[i] - (i == 0 ? 0 : x[i-1]));
        // Wait for the coin
        total_time += T;
    }
    // Move to the exit
    total_time += E - x[N-1];
    
    cout << total_time << "\n";
    
    return 0;
}

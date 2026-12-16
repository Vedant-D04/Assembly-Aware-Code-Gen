#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long L, N;
    cin >> L >> N;
    
    vector<long long> X(N);
    for(long long &x : X) cin >> x;
    
    long long max_distance = 0;
    long long current_position = 0;
    
    for(int i = 0; i < N; ++i){
        long long ccw = X[i] - current_position;
        long long cw = L - X[i] + current_position;
        
        long long distance = max(ccw, cw);
        max_distance += distance;
        
        current_position = X[i];
    }
    
    cout << max_distance;
}

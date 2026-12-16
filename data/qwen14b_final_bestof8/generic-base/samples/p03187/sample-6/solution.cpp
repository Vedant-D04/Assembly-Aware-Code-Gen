#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll L, N;
    cin >> L >> N;
    
    vector<ll> X(N);
    for(int i = 0; i < N; ++i) cin >> X[i];
    
    sort(X.begin(), X.end());
    
    ll max_distance = 0;
    
    // Try starting at each tree and going in both directions
    for(int start = 0; start < N; ++start) {
        ll current = X[start];
        ll distance = 0;
        
        // Go clockwise
        for(int i = start + 1; i < N; ++i) {
            distance += (X[i] - current);
            current = X[i];
        }
        distance += (L - current + X[0]);
        
        // Go counter-clockwise
        current = X[start];
        for(int i = start - 1; i >= 0; --i) {
            distance += (current - X[i]);
            current = X[i];
        }
        distance += (X[N-1] - current + L);
        
        max_distance = max(max_distance, distance);
    }
    
    cout << max_distance << "\n";
    
    return 0;
}

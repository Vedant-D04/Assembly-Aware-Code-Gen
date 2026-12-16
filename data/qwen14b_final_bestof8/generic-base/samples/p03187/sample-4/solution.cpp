#include <bits/stdc++.h>
using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    
    vector<long long> X(N);
    for(auto& x : X) cin >> x;
    
    sort(X.begin(), X.end());
    
    long long max_distance = 0;
    long long last_pos = 0;
    
    // Calculate distances counter-clockwise
    for(int i = 0; i < N; ++i) {
        max_distance = max(max_distance, X[i] - last_pos);
        last_pos = X[i];
    }
    max_distance = max(max_distance, L - last_pos + X[0]);
    
    last_pos = L;
    // Calculate distances clockwise
    for(int i = N - 1; i >= 0; --i) {
        max_distance = max(max_distance, last_pos - X[i]);
        last_pos = X[i];
    }
    max_distance = max(max_distance, X[N - 1] + L - last_pos);
    
    cout << max_distance;
}

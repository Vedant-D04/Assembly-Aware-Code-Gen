#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    
    vector<long long> X(N);
    for(auto &x : X) cin >> x;
    
    // Add the virtual positions considering the circular nature of the lake
    vector<long long> X2 = X;
    for(auto &x : X) {
        X2.push_back(x + L);
        X2.push_back(x - L);
    }
    
    // Sort the positions to facilitate finding the maximum distance
    sort(X2.begin(), X2.end());
    
    long long max_distance = 0;
    for(int i = 0; i < N; ++i) {
        // Find the next unburnt tree in both directions
        auto it = lower_bound(X2.begin(), X2.end(), X[i] + L);
        long long next_ccw = *it - X[i];
        
        it = lower_bound(X2.begin(), X2.end(), X[i] - L);
        long long next_cw = X[i] - *it;
        
        // Calculate the distance for both directions
        long long distance_ccw = next_ccw;
        long long distance_cw = next_cw;
        
        // Update the maximum distance
        max_distance = max(max_distance, max(distance_ccw, distance_cw));
    }
    
    cout << max_distance << endl;
    
    return 0;
}

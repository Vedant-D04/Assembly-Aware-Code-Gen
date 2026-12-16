#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    
    vector<long long> X(N);
    for(int i = 0; i < N; ++i) {
        cin >> X[i];
    }
    
    // Sort the coordinates of the trees
    sort(X.begin(), X.end());
    
    // Calculate the distances between consecutive trees
    vector<long long> dists;
    for(int i = 1; i < N; ++i) {
        dists.push_back(X[i] - X[i-1]);
    }
    // Add the distance from the last tree to the first tree going clockwise
    dists.push_back(L - X[N-1] + X[0]);
    
    // Calculate the maximum distance Takahashi can walk
    long long max_distance = 0;
    for(int i = 0; i < N; ++i) {
        // Distance to the next tree counter-clockwise
        long long ccw_dist = X[i] - (i > 0 ? X[i-1] : 0);
        // Distance to the next tree clockwise
        long long cw_dist = (i < N-1 ? X[i+1] : L) - X[i];
        
        // Find the maximum distance by considering both directions
        max_distance = max(max_distance, max(ccw_dist, cw_dist));
    }
    
    // The total distance is the sum of the maximum distances for each tree
    cout << max_distance * N << endl;
    
    return 0;
}

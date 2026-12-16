#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    
    vector<long long> X(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i];
    }
    
    // Sort the coordinates of the trees
    sort(X.begin(), X.end());
    
    long long max_distance = 0;
    long long last_position = 0;
    
    // Calculate the maximum distance for each possible starting point
    for (int i = 0; i < N; ++i) {
        // Counter-clockwise distance
        long long ccw_distance = X[i] - last_position;
        // Clockwise distance
        long long cw_distance = L - (X[i] - last_position);
        
        max_distance += max(ccw_distance, cw_distance);
        last_position = X[i];
    }
    
    // Add the remaining distance after the last tree
    long long remaining_ccw = X[0] + (L - last_position);
    long long remaining_cw = L - (X[0] + (L - last_position));
    
    max_distance += max(remaining_ccw, remaining_cw);
    
    cout << max_distance << endl;
    
    return 0;
}

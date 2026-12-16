#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    
    vector<long long> X(N);
    for(long long &x : X) {
        cin >> x;
    }
    
    // Sort the coordinates of the trees
    sort(X.begin(), X.end());
    
    // Calculate the maximum distance
    long long max_distance = 0;
    
    // Consider the distance from the last tree to the first tree in both directions
    max_distance = max(max_distance, X[0] + (L - X[N-1]));
    max_distance = max(max_distance, X[N-1] + (L - X[0]));
    
    // Consider the distance between consecutive trees in both directions
    for(long long i = 0; i < N - 1; ++i) {
        max_distance = max(max_distance, X[i+1] - X[i]);
        max_distance = max(max_distance, L - (X[i+1] - X[i]));
    }
    
    cout << max_distance << endl;
    
    return 0;
}

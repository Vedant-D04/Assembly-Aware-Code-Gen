#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    
    vector<long long> X(N);
    for(auto &x : X) cin >> x;
    
    // Add the starting point 0 and the ending point L to the list of coordinates
    X.push_back(0);
    X.push_back(L);
    
    // Sort the coordinates
    sort(X.begin(), X.end());
    
    long long max_distance = 0;
    
    // Calculate the distances between consecutive points
    for(int i = 1; i < X.size(); ++i) {
        max_distance = max(max_distance, X[i] - X[i-1]);
    }
    
    // Also consider the distance from the last point back to the first point
    max_distance = max(max_distance, L + X[0] - X.back());
    
    // The answer is the maximum distance multiplied by the number of trees
    cout << max_distance * N << endl;
    
    return 0;
}

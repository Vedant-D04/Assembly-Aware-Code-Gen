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
    
    // Add the distance from the last tree to the first tree
    dists.push_back(L - X[N-1] + X[0]);
    
    // Find the maximum distance
    long long max_dist = *max_element(dists.begin(), dists.end());
    
    // The longest possible total distance is twice the maximum distance
    cout << 2 * max_dist << endl;
    
    return 0;
}

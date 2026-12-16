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
    
    // Sort the coordinates to process them in order
    sort(X.begin(), X.end());
    
    // Calculate the distances between consecutive trees
    vector<long long> dists;
    for(int i = 1; i < N; ++i) {
        dists.push_back(X[i] - X[i-1]);
    }
    // Add the distance from the last tree to the first tree considering the lake's perimeter
    dists.push_back(L - X[N-1] + X[0]);
    
    // Sort the distances in descending order to maximize the total distance
    sort(dists.rbegin(), dists.rend());
    
    // Sum up the first N-1 distances to get the longest possible total distance
    long long total_distance = 0;
    for(int i = 0; i < N-1; ++i) {
        total_distance += dists[i];
    }
    
    cout << total_distance << endl;
    
    return 0;
}

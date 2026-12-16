#include <bits/stdc++.h>
using namespace std;

int main(){
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x : X) cin >> x;
    
    // Sort the coordinates of the trees
    sort(X.begin(), X.end());
    
    // Initialize the maximum distance
    long long max_distance = 0;
    
    // Calculate the maximum distance by considering both directions
    // Counter-clockwise first
    long long current_position = 0;
    for(int i = 0; i < N; ++i){
        long long distance = X[i] - current_position;
        max_distance = max(max_distance, distance);
        current_position = X[i];
    }
    // Add the remaining distance after the last tree in counter-clockwise direction
    max_distance = max(max_distance, L - current_position + X[0]);
    
    // Clockwise direction
    current_position = 0;
    for(int i = N-1; i >= 0; --i){
        long long distance = current_position - X[i] + L;
        max_distance = max(max_distance, distance);
        current_position = X[i];
    }
    // Add the remaining distance after the first tree in clockwise direction
    max_distance = max(max_distance, X[N-1] - current_position + L);
    
    cout << max_distance << endl;
}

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
    
    // Sort the trees by their coordinates
    sort(X.begin(), X.end());
    
    // Initialize the maximum distance
    long long max_distance = 0;
    
    // Calculate the distance for both clockwise and counter-clockwise directions
    for(int start_direction = 0; start_direction < 2; ++start_direction) {
        long long current_position = 0;
        bool trees_burnt[N] = {false};
        long long total_distance = 0;
        
        while(true) {
            long long next_tree = -1;
            long long next_distance = L + 1;
            
            // Find the next tree to burn
            for(int i = 0; i < N; ++i) {
                if(!trees_burnt[i]) {
                    long long distance = 0;
                    if(start_direction == 0) {
                        distance = (X[i] - current_position + L) % L;
                    } else {
                        distance = (current_position - X[i] + L) % L;
                    }
                    
                    if(distance < next_distance) {
                        next_distance = distance;
                        next_tree = i;
                    }
                }
            }
            
            // If no more trees are left to burn, break the loop
            if(next_tree == -1) {
                break;
            }
            
            // Burn the tree and add the distance to the total distance
            trees_burnt[next_tree] = true;
            total_distance += next_distance;
            current_position = X[next_tree];
        }
        
        // Update the maximum distance
        max_distance = max(max_distance, total_distance);
    }
    
    cout << max_distance << endl;
    
    return 0;
}

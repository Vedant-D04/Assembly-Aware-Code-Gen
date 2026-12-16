#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    long long E, T;
    cin >> N >> E >> T;
    
    vector<long long> x(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i];
    }
    
    // Calculate the time to give candies to each bear and collect the coins
    long long total_time = 0;
    long long current_position = 0;
    
    for (int i = 0; i < N; ++i) {
        // Move to the bear's position
        total_time += abs(x[i] - current_position);
        current_position = x[i];
        
        // Wait for the coin
        total_time += T;
        
        // Move to the next bear's position or to the exit if it's the last bear
        if (i == N - 1) {
            total_time += abs(E - current_position);
        } else {
            total_time += abs(x[i + 1] - current_position);
        }
        current_position = x[i + 1];
    }
    
    // Output the total time
    cout << total_time << endl;
    
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, E, T;
    cin >> N >> E >> T;
    
    vector<int> bears(N);
    for (int i = 0; i < N; ++i) {
        cin >> bears[i];
    }
    
    long long total_time = 0;
    for (int i = 0; i < N; ++i) {
        // Move to the bear's position
        total_time += abs(bears[i] - (i == 0 ? 0 : bears[i-1]));
        
        // Wait for the coin
        total_time += T;
    }
    
    // Move to the exit
    total_time += abs(E - bears[N-1]);
    
    cout << total_time << endl;
    
    return 0;
}

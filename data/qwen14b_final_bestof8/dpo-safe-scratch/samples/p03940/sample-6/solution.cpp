#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N, E, T;
    cin >> N >> E >> T;
    
    vector<int> x(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i];
    }
    
    long long total_time = 0;
    
    for (int i = 0; i < N; ++i) {
        // Time to reach the bear
        total_time += x[i];
        
        // Time to wait for the coin
        total_time += T;
        
        // Time to move to the next bear or the exit
        if (i == N - 1) {
            total_time += E - x[i];
        } else {
            total_time += x[i + 1] - x[i];
        }
    }
    
    cout << total_time << endl;
    
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, E, T;
    cin >> N >> E >> T;
    
    vector<int> x(N);
    for(int i = 0; i < N; ++i) {
        cin >> x[i];
    }
    
    long long totalTime = 0;
    int currentTime = 0;
    
    for(int i = 0; i < N; ++i) {
        // Move to the bear's position
        currentTime += abs(x[i] - currentTime);
        
        // Wait for the coin to appear
        if(currentTime < x[i]) {
            currentTime = x[i];
        }
        currentTime += T;
        
        // Collect the coin
        totalTime += currentTime - x[i];
    }
    
    // Move to the exit
    totalTime += abs(E - currentTime);
    
    cout << totalTime << endl;
    
    return 0;
}

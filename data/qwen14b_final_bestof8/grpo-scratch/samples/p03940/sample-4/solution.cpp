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
    
    long long ans = 0;
    long long currentTime = 0;
    
    for(int i = 0; i < N; ++i) {
        // Move to the bear's position
        ans += abs(x[i] - currentTime);
        currentTime = x[i];
        
        // Wait for the coin
        if(currentTime + T > x[i]) {
            currentTime += T;
        }
        
        // Pick up the coin
        ans += abs(x[i] - currentTime);
        currentTime = x[i];
    }
    
    // Move to the exit
    ans += abs(E - currentTime);
    
    cout << ans << endl;
    
    return 0;
}

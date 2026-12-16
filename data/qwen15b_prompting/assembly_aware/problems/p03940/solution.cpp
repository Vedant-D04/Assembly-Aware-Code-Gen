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
    
    long long ans = 0;
    for (int i = 0; i < N; ++i) {
        if (x[i] == 0) continue;
        
        // Calculate the time to reach the bear
        long long time_to_bear = abs(x[i]) / T;
        
        // Add the time to wait for the coin
        ans += time_to_bear * T;
        
        // Move to the bear's position
        ans += abs(x[i]);
    }
    
    // Add the time to move to the exit
    ans += abs(E);
    
    cout << ans << endl;
    
    return 0;
}

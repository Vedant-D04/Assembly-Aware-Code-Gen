#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x : X) cin >> x;
    
    // Add artificial trees at positions 0 and L to simplify calculations
    X.push_back(0);
    X.push_back(L);
    sort(X.begin(), X.end());
    
    long long max_distance = 0;
    for(int i = 0; i <= N; ++i) {
        long long ccw = X[i+1] - X[i];
        long long cw = X[i] - X[i-1] + L;
        max_distance += max(ccw, cw);
    }
    
    cout << max_distance << endl;
    return 0;
}

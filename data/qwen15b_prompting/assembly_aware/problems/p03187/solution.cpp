#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int L, N;
    cin >> L >> N;
    
    vector<int> X(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i];
    }
    
    sort(X.begin(), X.end());
    
    long long ans = 0;
    int start = 0;
    
    while (true) {
        bool found = false;
        
        // Check clockwise direction
        for (int i = start + 1; i < N; ++i) {
            if (X[i] != X[start]) {
                found = true;
                break;
            }
        }
        
        if (!found) {
            break;
        }
        
        ans += X[N - 1] - X[start];
        start = N - 1;
    }
    
    // Check counter-clockwise direction
    for (int i = start - 1; i >= 0; --i) {
        if (X[i] != X[start]) {
            found = true;
            break;
        }
    }
    
    if (found) {
        ans += X[start] - X[0];
    }
    
    cout << ans << endl;
    
    return 0;
}

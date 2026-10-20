#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int T;
    cin >> T;
    
    while (T--) {
        int N, D;
        cin >> N >> D;
        
        // If N == 1, we can't use the machine, so the maximum sum is just D
        if (N == 1) {
            cout << D << endl;
            continue;
        }
        
        // If N > 1, we can always generate cookies with the maximum possible taste
        // The maximum taste we can generate is 127, and we can generate N-1 such cookies
        // plus the initial cookie with taste D
        int max_sum = D + (N - 1) * 127;
        
        cout << max_sum << endl;
    }
    
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    while (cin >> N >> K) {
        if (N == 0 && K == 0) break;
        
        vector<int> S(K);
        for (int i = 0; i < K; ++i) {
            cin >> S[i];
        }
        
        vector<vector<int>> B(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> B[i][j];
            }
        }
        
        // Create a copy of S to use during the assignment process
        vector<int> available(S);
        
        // Try to assign blood types to each vampire
        bool possible = true;
        for (int i = 0; i < N; ++i) {
            vector<int> needed(B[i]);
            // Try to assign blood types in descending order of need
            sort(needed.begin(), needed.end(), greater<int>());
            sort(available.begin(), available.end(), greater<int>());
            
            for (int j = 0; j < K; ++j) {
                if (needed[j] > available[j]) {
                    possible = false;
                    break;
                }
                available[j] -= needed[j];
            }
            
            if (!possible) break;
        }
        
        cout << (possible ? "Yes" : "No") << endl;
    }
    return 0;
}

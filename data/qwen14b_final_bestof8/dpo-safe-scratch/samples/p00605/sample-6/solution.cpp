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
        
        // Create a copy of S to use for matching
        vector<int> available(S.begin(), S.end());
        
        bool canServeAll = true;
        for (int i = 0; i < N; ++i) {
            vector<int> requirement(K);
            for (int j = 0; j < K; ++j) {
                requirement[j] = B[i][j];
            }
            
            // Try to serve the i-th vampire
            bool served = false;
            do {
                bool canBeServed = true;
                for (int j = 0; j < K; ++j) {
                    if (available[j] < requirement[j]) {
                        canBeServed = false;
                        break;
                    }
                }
                
                if (canBeServed) {
                    for (int j = 0; j < K; ++j) {
                        available[j] -= requirement[j];
                    }
                    served = true;
                    break;
                }
            } while (next_permutation(requirement.begin(), requirement.end()));
            
            if (!served) {
                canServeAll = false;
                break;
            }
        }
        
        if (canServeAll) {
            cout << "Yes" << endl;
        } else {
            cout << "No" << endl;
        }
    }
    
    return 0;
}

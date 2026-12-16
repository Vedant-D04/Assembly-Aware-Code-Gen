#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, vector<int>& S, vector<vector<int>>& B) {
    // Create a matrix to store the remaining blood needed for each vampire
    vector<vector<int>> remaining(N, vector<int>(K));
    
    // Calculate the remaining blood needed for each vampire
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            remaining[i][j] = B[i][j];
        }
    }
    
    // Try to satisfy the blood requirements using the available blood types
    for (int i = 0; i < N; ++i) {
        bool satisfied = false;
        
        // Try to find a combination of blood types that satisfies the current vampire's requirement
        do {
            bool valid = true;
            for (int j = 0; j < K; ++j) {
                if (remaining[i][j] > S[j]) {
                    valid = false;
                    break;
                }
            }
            
            if (valid) {
                satisfied = true;
                for (int j = 0; j < K; ++j) {
                    S[j] -= remaining[i][j];
                }
                break;
            }
        } while (next_permutation(remaining[i].begin(), remaining[i].end()));
        
        if (!satisfied) {
            return false;
        }
    }
    
    return true;
}

int main() {
    int N, K;
    while (cin >> N >> K) {
        if (N == 0 && K == 0) {
            break;
        }
        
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
        
        if (canPrepareDinner(N, K, S, B)) {
            cout << "Yes" << endl;
        } else {
            cout << "No" << endl;
        }
    }
    
    return 0;
}

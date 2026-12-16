#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, const vector<int>& S, const vector<vector<int>>& B) {
    vector<int> required(K, 0);
    
    // Calculate the total amount of each blood type needed
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            required[j] += B[i][j];
        }
    }
    
    // Check if the available blood types in the fridge are sufficient
    for (int i = 0; i < K; ++i) {
        if (required[i] > S[i]) {
            return false;
        }
    }
    
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    while (true) {
        int N, K;
        cin >> N >> K;
        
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
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, const vector<int>& S, const vector<vector<int>>& B) {
    // Create a copy of available blood amounts
    vector<int> availableBlood = S;
    
    // Try to satisfy each vampire's blood requirement
    for (int i = 0; i < N; ++i) {
        // Find the maximum multiple of current requirements that can be satisfied
        vector<int> requiredBlood(K);
        for (int j = 0; j < K; ++j) {
            requiredBlood[j] = B[i][j];
        }
        
        // Sort required blood in descending order to maximize the use of available blood
        sort(requiredBlood.begin(), requiredBlood.end(), greater<int>());
        sort(availableBlood.begin(), availableBlood.end(), greater<int>());
        
        bool canSatisfy = true;
        for (int j = 0; j < K; ++j) {
            if (requiredBlood[j] > availableBlood[j]) {
                canSatisfy = false;
                break;
            }
        }
        
        if (!canSatisfy) {
            return false;
        }
        
        // Deduct the used blood from available blood
        for (int j = 0; j < K; ++j) {
            availableBlood[j] -= requiredBlood[j];
        }
    }
    
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, K;
    while (cin >> N >> K && (N != 0 || K != 0)) {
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

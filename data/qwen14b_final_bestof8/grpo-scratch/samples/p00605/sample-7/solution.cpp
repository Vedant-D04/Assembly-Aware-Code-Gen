#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(const vector<int>& availableBlood, const vector<vector<int>>& requirements) {
    int n = requirements.size();
    int k = requirements[0].size();
    
    // Create a copy of available blood to modify during the process
    vector<int> currentBlood = availableBlood;
    
    // Try to satisfy each vampire's requirement
    for (int i = 0; i < n; ++i) {
        // Check if we can satisfy the i-th vampire's requirement
        bool canSatisfy = true;
        for (int j = 0; j < k; ++j) {
            if (requirements[i][j] > currentBlood[j]) {
                canSatisfy = false;
                break;
            }
        }
        
        // If we can't satisfy, return false
        if (!canSatisfy) {
            return false;
        }
        
        // Subtract the used blood from the current blood stock
        for (int j = 0; j < k; ++j) {
            currentBlood[j] -= requirements[i][j];
        }
    }
    
    // If we could satisfy all requirements, return true
    return true;
}

int main() {
    int N, K;
    while (true) {
        cin >> N >> K;
        if (N == 0 && K == 0) {
            break;
        }
        
        vector<int> availableBlood(K);
        for (int i = 0; i < K; ++i) {
            cin >> availableBlood[i];
        }
        
        vector<vector<int>> requirements(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> requirements[i][j];
            }
        }
        
        if (canPrepareDinner(availableBlood, requirements)) {
            cout << "Yes" << endl;
        } else {
            cout << "No" << endl;
        }
    }
    
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, vector<int> S, vector<vector<int>> B) {
    vector<int> required(K, 0);
    
    // Calculate the total amount of blood needed for each type
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            required[j] += B[i][j];
        }
    }
    
    // Check if we have enough blood in the fridge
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
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}

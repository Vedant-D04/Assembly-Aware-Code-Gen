#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, const vector<int>& S, const vector<vector<int>>& B) {
    vector<int> totalNeeded(K, 0);

    // Calculate the total amount of each blood type needed
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            totalNeeded[j] += B[i][j];
        }
    }

    // Check if the available blood types in the fridge can satisfy the needs
    for (int j = 0; j < K; ++j) {
        if (totalNeeded[j] > S[j]) {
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

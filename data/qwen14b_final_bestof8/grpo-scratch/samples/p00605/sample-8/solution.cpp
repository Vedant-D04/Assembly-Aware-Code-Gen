#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, vector<int>& fridge, vector<vector<int>>& requirements) {
    // Convert the fridge blood amounts to a long long to prevent overflow
    vector<long long> fridgeLL(fridge.begin(), fridge.end());

    // Sort the fridge blood amounts in descending order
    sort(fridgeLL.begin(), fridgeLL.end(), greater<long long>());

    // Iterate over each requirement
    for (int i = 0; i < N; ++i) {
        // Sort the current vampire's requirements in ascending order
        sort(requirements[i].begin(), requirements[i].end());

        // Try to fulfill the current vampire's requirements
        for (int j = 0; j < K; ++j) {
            if (requirements[i][j] > fridgeLL[j]) {
                return false;
            }
            fridgeLL[j] -= requirements[i][j];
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

        vector<int> fridge(K);
        for (int i = 0; i < K; ++i) {
            cin >> fridge[i];
        }

        vector<vector<int>> requirements(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> requirements[i][j];
            }
        }

        if (canPrepareDinner(N, K, fridge, requirements)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}

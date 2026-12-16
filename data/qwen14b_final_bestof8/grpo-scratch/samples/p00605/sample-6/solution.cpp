#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    while (true) {
        int N, K;
        cin >> N >> K;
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
        vector<int> available(S);

        bool canServeAll = true;
        for (int i = 0; i < N; ++i) {
            // Try to match the requirements of the i-th vampire
            vector<int> currentNeed(B[i]);
            bool found = false;

            do {
                // Check if we can satisfy the current permutation of needs
                bool possible = true;
                for (int j = 0; j < K; ++j) {
                    if (available[j] < currentNeed[j]) {
                        possible = false;
                        break;
                    }
                }

                if (possible) {
                    found = true;
                    for (int j = 0; j < K; ++j) {
                        available[j] -= currentNeed[j];
                    }
                    break;
                }

                // Generate the next permutation of currentNeed
            } while (next_permutation(currentNeed.begin(), currentNeed.end()));

            if (!found) {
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

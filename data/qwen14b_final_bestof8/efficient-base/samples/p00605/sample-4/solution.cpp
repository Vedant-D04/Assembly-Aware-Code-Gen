#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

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

        bool possible = true;
        for (int i = 0; i < N; ++i) {
            vector<int> required(K);
            for (int j = 0; j < K; ++j) {
                required[j] += B[i][j];
            }

            vector<pair<int, int>> req_pairs;
            for (int j = 0; j < K; ++j) {
                if (required[j] > 0) {
                    req_pairs.emplace_back(required[j], j);
                }
            }

            sort(req_pairs.begin(), req_pairs.end());

            vector<int> sorted_S = S;
            sort(sorted_S.begin(), sorted_S.end());

            int j = 0;
            for (const auto& [req, idx] : req_pairs) {
                if (j >= K || sorted_S[j] < req) {
                    possible = false;
                    break;
                }
                sorted_S[j] -= req;
                j++;
            }

            if (!possible) {
                break;
            }
        }

        cout << (possible ? "Yes\n" : "No\n");
    }

    return 0;
}

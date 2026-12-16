#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, K;
        cin >> N >> K;
        if (N == 0 && K == 0) break;

        vector<int> blood_types(K);
        for (int i = 0; i < K; ++i) {
            cin >> blood_types[i];
        }

        vector<vector<int>> vampires(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> vampires[i][j];
            }
        }

        vector<int> required(K, 0);
        for (const auto& v : vampires) {
            for (int j = 0; j < K; ++j) {
                required[j] += v[j];
            }
        }

        bool possible = true;
        for (int i = 0; i < K; ++i) {
            if (blood_types[i] < required[i]) {
                possible = false;
                break;
            }
        }

        cout << (possible ? "Yes" : "No") << "\n";
    }

    return 0;
}

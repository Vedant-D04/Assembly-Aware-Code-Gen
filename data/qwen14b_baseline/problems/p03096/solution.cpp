#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    vector<int> C(N);
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
    }

    unordered_map<int, vector<int>> color_positions;
    for (int i = 0; i < N; ++i) {
        color_positions[C[i]].push_back(i);
    }

    long long result = 1;
    for (auto& [color, positions] : color_positions) {
        if (positions.size() > 1) {
            long long ways = 1;
            for (size_t i = 1; i < positions.size(); ++i) {
                ways = (ways * (positions[i] - positions[i - 1])) % MOD;
            }
            result = (result * ways) % MOD;
        }
    }

    cout << result << endl;
    return 0;
}

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    long long H, W, M;
    cin >> H >> W >> M;

    unordered_map<long long, long long> row_count;
    unordered_map<long long, long long> col_count;
    vector<pair<long long, long long>> targets(M);

    for (long long i = 0; i < M; ++i) {
        long long h, w;
        cin >> h >> w;
        targets[i] = {h, w};
        row_count[h]++;
        col_count[w]++;
    }

    long long max_targets = 0;
    for (const auto& target : targets) {
        long long h = target.first;
        long long w = target.second;
        long long current_targets = row_count[h] + col_count[w] - 1;
        max_targets = max(max_targets, current_targets);
    }

    cout << max_targets << endl;
    return 0;
}

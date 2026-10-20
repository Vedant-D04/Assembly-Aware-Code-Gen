#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;

    vector<pair<int, char>> desires;
    unordered_map<int, unordered_map<int, char>> grid;

    for (int i = 0; i < N; ++i) {
        int x, y;
        char c;
        cin >> x >> y >> c;
        desires.emplace_back(x, c);
        grid[x][y] = c;
    }

    int max_satisfied = 0;

    for (const auto& [x, c] : desires) {
        int count = 0;
        bool valid = true;

        for (int dx = 0; dx < K && valid; ++dx) {
            for (int dy = 0; dy < K && valid; ++dy) {
                int nx = x + dx;
                int ny = y + dy;
                if (grid.find(nx) != grid.end() && grid[nx].find(ny) != grid[nx].end()) {
                    if (grid[nx][ny] != c) {
                        valid = false;
                    }
                } else {
                    count++;
                }
            }
        }

        if (valid) {
            max_satisfied += count;
        }
    }

    cout << max_satisfied << endl;

    return 0;
}

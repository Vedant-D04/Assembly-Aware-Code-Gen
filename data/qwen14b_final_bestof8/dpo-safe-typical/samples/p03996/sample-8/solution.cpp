#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m, q;
    cin >> n >> m >> q;
    vector<int> operations(q);
    for (int i = 0; i < q; ++i) {
        cin >> operations[i];
        operations[i]--;
    }

    unordered_map<int, int> last_pos;
    vector<vector<int>> positions(m, vector<int>(n, -1));

    for (int i = q - 1; i >= 0; --i) {
        int a = operations[i];
        if (last_pos.find(a) == last_pos.end()) {
            last_pos[a] = 0;
        }
        int pos = last_pos[a];
        if (pos < n) {
            positions[a][pos] = i;
            last_pos[a]++;
        }
    }

    vector<int> first(n), last(n);
    for (int j = 0; j < n; ++j) {
        int min_pos = -1;
        int max_pos = -1;
        for (int i = 0; i < m; ++i) {
            if (positions[i][j] != -1) {
                if (min_pos == -1 || positions[i][j] < min_pos) {
                    min_pos = positions[i][j];
                }
                if (max_pos == -1 || positions[i][j] > max_pos) {
                    max_pos = positions[i][j];
                }
            }
        }
        if (min_pos == -1) {
            min_pos = q;
        }
        first[j] = min_pos;
        last[j] = max_pos;
    }

    bool possible = true;
    for (int i = 0; i < m - 1; ++i) {
        int min_first = *min_element(first.begin(), first.end());
        int max_last = *max_element(last.begin(), last.end());
        if (min_first > max_last) {
            possible = false;
            break;
        }
        for (int j = 0; j < n; ++j) {
            if (first[j] != min_first || last[j] != max_last) {
                possible = false;
                break;
            }
        }
        if (!possible) {
            break;
        }
        for (int j = 0; j < n; ++j) {
            first[j]++;
            last[j]--;
        }
    }

    cout << (possible ? "Yes" : "No") << '\n';
}

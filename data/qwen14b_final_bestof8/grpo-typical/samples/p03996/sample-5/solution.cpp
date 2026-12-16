#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> operations(q);
    for(int i = 0; i < q; ++i) {
        cin >> operations[i];
        operations[i]--;
    }

    vector<int> last_seen(m, -1);
    vector<vector<int>> positions(n);

    for(int i = q - 1; i >= 0; --i) {
        int a = operations[i];
        if(last_seen[a] == -1) {
            positions.back().push_back(a);
            last_seen[a] = n - 1;
        } else {
            int pos = last_seen[a];
            if(pos > 0 && positions[pos - 1].empty()) {
                positions[pos - 1].push_back(a);
                last_seen[a] = pos - 1;
            }
        }
    }

    vector<bool> seen(m, false);
    for(int x : positions.front()) {
        seen[x] = true;
    }
    for(int i = 0; i < m; ++i) {
        if(!seen[i]) {
            positions.front().push_back(i);
        }
    }

    fill(seen.begin(), seen.end(), false);
    for(int x : positions.back()) {
        seen[x] = true;
    }
    for(int i = 0; i < m; ++i) {
        if(!seen[i]) {
            positions.back().push_back(i);
        }
    }

    if(positions.front() == positions.back()) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }
}

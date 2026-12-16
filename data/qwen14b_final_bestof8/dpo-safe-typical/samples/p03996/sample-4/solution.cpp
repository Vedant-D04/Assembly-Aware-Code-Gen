#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> ops(q);
    for(int i = 0; i < q; i++) {
        cin >> ops[i];
        ops[i]--;
    }

    unordered_map<int, vector<int>> positions;
    for(int i = q-1; i >= 0; i--) {
        int op = ops[i];
        positions[op].push_back(i);
    }

    vector<unordered_set<int>> groups(n);
    int current_group = 0;
    for(int i = 0; i < m; i++) {
        if(positions.count(i) && positions[i].size() >= n) {
            for(int j = 0; j < n; j++) {
                int pos = positions[i][j];
                groups[j].insert(pos);
            }
        }
    }

    bool all_same = true;
    for(int i = 1; i < n; i++) {
        if(groups[i] != groups[0]) {
            all_same = false;
            break;
        }
    }

    if(all_same) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

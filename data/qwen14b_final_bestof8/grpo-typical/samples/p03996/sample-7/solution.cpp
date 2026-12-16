#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> aa(q);
    for(int i = 0; i < q; i++) {
        cin >> aa[i];
        aa[i]--;
    }

    vector<vector<int>> pos(m);
    vector<int> last_pos(m, -1);
    for(int i = q - 1; i >= 0; i--) {
        int a = aa[i];
        if(last_pos[a] == -1) {
            last_pos[a] = pos.size();
            pos.push_back({a});
        } else {
            pos[last_pos[a]].push_back(a);
        }
    }

    vector<int> target(m);
    for(int i = 0; i < m; i++) {
        target[i] = i;
    }

    for(int i = 0; i < n; i++) {
        if(i == 0 || pos != target) {
            pos = target;
        }
    }

    if(pos == target) {
        cout << "Yes" << '\n';
    } else {
        cout << "No" << '\n';
    }

    return 0;
}

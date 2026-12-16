#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> operations(q);
    for(int i = 0; i < q; i++) {
        cin >> operations[i];
        operations[i]--;
    }

    vector<int> last_seen(m, -1);
    vector<vector<int>> positions(n);

    for(int i = q - 1; i >= 0; i--) {
        int a = operations[i];
        if(last_seen[a] == -1) {
            positions[n - 1].push_back(a);
            last_seen[a] = n - 1;
        } else {
            if(last_seen[a] < n - 1) {
                positions[last_seen[a]].push_back(a);
                last_seen[a]++;
            }
        }
    }

    vector<bool> seen(m, false);
    for(int x : positions[0]) seen[x] = true;
    for(int i = 0; i < m; i++) {
        if(!seen[i]) positions[0].push_back(i);
    }

    fill(seen.begin(), seen.end(), false);
    for(int x : positions[n - 1]) seen[x] = true;
    for(int i = 0; i < m; i++) {
        if(!seen[i]) positions[n - 1].push_back(i);
    }

    if(positions[0] == positions[n - 1]) cout << "Yes" << '\n';
    else cout << "No" << '\n';

    return 0;
}

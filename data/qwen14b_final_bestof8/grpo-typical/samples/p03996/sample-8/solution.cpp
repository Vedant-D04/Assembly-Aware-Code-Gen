#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> aa(q);
    for(int i = 0; i < q; ++i) {
        cin >> aa[i];
        aa[i]--;
    }

    vector<vector<int>> v(n, vector<int>(m));
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            v[i][j] = j;
        }
    }

    for(int i = 0; i < q; ++i) {
        int a = aa[i];
        for(int j = 0; j < n; ++j) {
            auto it = find(v[j].begin(), v[j].end(), a);
            if(it != v[j].end()) {
                rotate(v[j].begin(), it, it + 1);
            }
        }
    }

    bool all_equal = true;
    for(int j = 1; j < n; ++j) {
        if(v[j] != v[0]) {
            all_equal = false;
            break;
        }
    }

    if(all_equal) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

#include <iostream>
#include <vector>
#include <array>
#include <algorithm>

using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    
    vector<int> ops(q);
    for(int i = 0; i < q; ++i) {
        cin >> ops[i];
        ops[i]--;
    }

    vector<array<int, 100005>> v(n, array<int, 100005>{});
    vector<int> b(m, 0);

    for(int i = q - 1; i >= 0; --i) {
        int a = ops[i];
        if(b[a] < n) {
            v[b[a]][0] = a;
            b[a]++;
        }
    }

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(j >= b[j]) {
                v[i][j] = j;
            }
        }
    }

    bool allEqual = true;
    for(int i = 1; i < n; ++i) {
        if(v[i] != v[0]) {
            allEqual = false;
            break;
        }
    }

    cout << (allEqual ? "Yes" : "No") << '\n';
}

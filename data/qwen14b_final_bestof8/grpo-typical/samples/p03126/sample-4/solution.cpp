#include <iostream>
#include <vector>

using namespace std;

inline void read_ints(vector<int>& v, int size) {
    for (int i = 0; i < size; ++i) {
        cin >> v[i];
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> k(n);
    vector<vector<int>> a(n);
    vector<int> r(m, 0);

    for (int i = 0; i < n; ++i) {
        cin >> k[i];
        a[i].resize(k[i]);
        read_ints(a[i], k[i]);
        for (int j = 0; j < k[i]; ++j) {
            ++r[a[i][j] - 1];
        }
    }

    int c = 0;
    for (int i = 0; i < m; ++i) {
        if (r[i] == n) {
            ++c;
        }
    }

    cout << c << '\n';

    return 0;
}

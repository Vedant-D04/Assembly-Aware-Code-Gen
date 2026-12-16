#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> k(n);
    vector<vector<int>> a(n, vector<int>());
    vector<int> r(m, 0);

    for(int i = 0; i < n; ++i) {
        cin >> k[i];
        for(int j = 0; j < k[i]; ++j) {
            int food;
            cin >> food;
            a[i].push_back(food - 1);
        }
    }

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < k[i]; ++j) {
            r[a[i][j]]++;
        }
    }

    int c = 0;
    for(int i = 0; i < m; ++i) {
        if(r[i] == n) {
            c++;
        }
    }

    cout << c << '\n';
    return 0;
}

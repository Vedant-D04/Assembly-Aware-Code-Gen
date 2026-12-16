#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> r(m, 0);

    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        for (int j = 0; j < k; ++j) {
            int a;
            cin >> a;
            r[a - 1]++;
        }
    }

    int c = 0;
    for (int i = 0; i < m; ++i) {
        if (r[i] == n) {
            c++;
        }
    }

    cout << c << '\n';

    return 0;
}

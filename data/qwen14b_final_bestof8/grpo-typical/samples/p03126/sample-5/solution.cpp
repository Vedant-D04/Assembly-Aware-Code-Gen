#include <iostream>
#include <vector>
#include <string.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> r(m, 0);

    for(int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        for(int j = 0; j < k; ++j) {
            int food;
            cin >> food;
            --food; // Adjust for zero-based indexing
            ++r[food];
        }
    }

    int c = 0;
    for(int i = 0; i < m; ++i) {
        if(r[i] == n) {
            ++c;
        }
    }

    cout << c << '\n';
}

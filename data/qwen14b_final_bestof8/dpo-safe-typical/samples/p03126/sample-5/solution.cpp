#include <iostream>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    int r[30] = {0}; // Initialize the array to zero

    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        bool seen[31] = {false}; // Track seen foods in this response
        for (int j = 0; j < k; ++j) {
            int food;
            cin >> food;
            if (!seen[food]) {
                seen[food] = true;
                ++r[food - 1];
            }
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

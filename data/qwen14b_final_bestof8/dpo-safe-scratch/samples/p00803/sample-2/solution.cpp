#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    auto is_cube = [](int x) {
        int y = round(cbrt(x));
        return y * y * y == x;
    };
    
    auto is_tetrahedral = [](int x) {
        int n = round((sqrt(8 * x + 1) - 1) / 2);
        return n * (n + 1) * (n + 2) / 6 == x;
    };
    
    vector<int> cubes;
    vector<int> tetrahedrals;
    
    // Precompute all possible cubic and tetrahedral numbers up to 151200
    for (int i = 0; i * i * i <= 151200; ++i) {
        cubes.push_back(i * i * i);
    }
    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= 151200; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }
    
    int x;
    while (cin >> x && x != 0) {
        if (x == 0) break;
        bool found = false;
        for (int i = cubes.size() - 1; i >= 0 && !found; --i) {
            int remaining = x - cubes[i];
            if (remaining < 0) continue;
            if (is_tetrahedral(remaining)) {
                cout << x << "\n";
                found = true;
                break;
            }
        }
        if (!found) {
            // If no combination is found, try to find the largest possible sum
            for (int i = cubes.size() - 1; i >= 0 && !found; --i) {
                int remaining = x - cubes[i];
                if (remaining < 0) continue;
                auto it = upper_bound(tetrahedrals.begin(), tetrahedrals.end(), remaining);
                if (it != tetrahedrals.begin()) {
                    cout << cubes[i] + *(--it) << "\n";
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            // If still not found, just output the largest cubic number <= x
            auto it = upper_bound(cubes.begin(), cubes.end(), x);
            cout << *(--it) << "\n";
        }
    }
    
    return 0;
}

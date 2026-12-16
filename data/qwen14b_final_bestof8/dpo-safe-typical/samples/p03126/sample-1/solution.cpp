#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> counts(m, 0);

    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        vector<bool> seen(m, false);
        for (int j = 0; j < k; ++j) {
            int food;
            cin >> food;
            if (!seen[food - 1]) {
                seen[food - 1] = true;
                ++counts[food - 1];
            }
        }
    }

    int commonFoods = 0;
    for (int count : counts) {
        if (count == n) {
            ++commonFoods;
        }
    }

    cout << commonFoods << '\n';

    return 0;
}

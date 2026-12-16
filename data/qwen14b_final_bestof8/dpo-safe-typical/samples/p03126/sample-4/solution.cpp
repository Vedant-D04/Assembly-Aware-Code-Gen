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
            --food;
            if (!seen[food]) {
                ++counts[food];
                seen[food] = true;
            }
        }
    }

    int common_count = 0;
    for (int count : counts) {
        if (count == n) {
            ++common_count;
        }
    }

    cout << common_count << '\n';

    return 0;
}
